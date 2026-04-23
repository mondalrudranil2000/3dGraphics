#include "helper/graphics"
#include "helper/list"
#include <SDL2/SDL.h>
#define eps 1e-5

// rotation
void rot(Point *p,float a,float b,float c){
	int x = p->x*cos(a)*cos(b) - p->y*sin(a)*cos(b) + p->z*sin(b);
	int y = p->x*(sin(a)*cos(c)+cos(a)*sin(b)*sin(c)) + p->y*(cos(a)*cos(c) - sin(a)*sin(b)*sin(c)) - p->z*cos(b)*sin(c);
	int z = p->x*(sin(a)*sin(c)-cos(a)*sin(b)*cos(c))+p->y*(cos(a)*sin(c)+sin(a)*sin(b)*cos(c))+p->z*cos(b)*cos(c);
	p->x=x;
	p->y=y;
	p->z=z;
}

// Updated rotation using Quaternions
void rotQ(Point *p, float angle, float ax, float ay, float az) {
    // 1. Create the rotation quaternion
    float half = angle / 2.0f;
    float s = sin(half);
    float q_w = cos(half);
    float q_x = ax * s;
    float q_y = ay * s;
    float q_z = az * s;

    // 2. The point as a quaternion (w=0)
    float p_x = p->x;
    float p_y = p->y;
    float p_z = p->z;

    // 3. Temporary product (q * p)
    float tw = -q_x * p_x - q_y * p_y - q_z * p_z;
    float tx =  q_w * p_x + q_y * p_z - q_z * p_y;
    float ty =  q_w * p_y + q_z * p_x - q_x * p_z;
    float tz =  q_w * p_z + q_x * p_y - q_y * p_x;

    // 4. Final product (temp * q_conjugate)
    // q_conjugate is {q_w, -q_x, -q_y, -q_z}
    p->x = tx * q_w + tw * (-q_x) + ty * (-q_z) - tz * (-q_y);
    p->y = ty * q_w + tw * (-q_y) + tz * (-q_x) - tx * (-q_z);
    p->z = tz * q_w + tw * (-q_z) + tx * (-q_y) - ty * (-q_x);
}


Point::Point(){
	x=0;y=0;z=0;ox=0;oy=0;oz=0;
}
Point::Point(std::initializer_list<float> li){
	list<float> pos(li);
	x=pos[0]; ox=0;
	y=pos[1]; oy=0;
	z=pos[2]; oz=0;
	pos.clear();
}
Point::Point(std::initializer_list<float> li,std::initializer_list<float> origin){
	list<float> pos(li);
	list<float> org(origin);
	x=pos[0];
	y=pos[1];
	z=pos[2];
	ox=org[0];
	oy=org[1];
	oz=org[2];
	pos.clear();
	org.clear();
}
void Point::add_neigh(initializer_list<float> a){
	neighbours.append(new Point(a));
}
void Point::add_neigh(Point& p){
	neighbours.append(&p);
}
Point::Point(const Point& p){
	x=p.x; ox=p.ox;
	y=p.y; oy=p.oy;
	z=p.z; oz=p.oz;
	neighbours=p.neighbours;
}	
void Point::operator =(const Point& p){
	x=p.x; ox=p.ox;
	y=p.y; oy=p.oy;
	z=p.z; oz=p.oz;
	neighbours=p.neighbours;
}
bool Point::operator==(const Point& p) const {
    // Check if coordinates are close enough (using a small epsilon for floats)
    return (abs(x - p.x) < 1e-5 && 
            abs(y - p.y) < 1e-5 && 
            abs(z - p.z) < 1e-5);
}

bool Point::operator!=(const Point& p) const {
    return !(*this == p);
}

Point Point::operator -(Point& p){
	Point r({x-p.x,y-p.y,z-p.z},{ox,oy,oz});
	return r;
}
void Point::draw(GWindow& window,float FOV,float camDist){
	float zDepth = z + camDist;
	float ozDepth = oz + camDist;
        // Prevent division by zero or rendering things behind the camera
     if (zDepth > 0.1f) {
         
		int originX = window.w/2 + (ox * FOV) / ozDepth;
        int originY = window.h/2 + (oy * FOV) / ozDepth;
		int xactual = originX + (x * FOV) / zDepth;
        int yactual = originY + (y * FOV) / zDepth;
		
         if(xactual > 0 && xactual < window.w && yactual > 0 && yactual < window.h) {
                window.fillCircle(xactual, yactual, 5, "blue", 0, "blue");  
                // Draw lines to neighbours using the same projection logic
                for(Point* p : neighbours) {
                    float nzDepth = p->z + camDist;
                    if (nzDepth > 0.1f) {
                        int xac = originX + (p->x * FOV) / nzDepth;
                        int yac = originY + (p->y * FOV) / nzDepth;
                        window.drawLine(xactual, yactual, xac, yac, 2, "blue");
                    }
                }
            }
        }
    }    
Triangle::Triangle():ox(0),oy(0),oz(0){}
Triangle::Triangle(Triangle& t){
	points = t.points;
	ox=t.ox;oy=t.oy;oz=t.oz;
	centroid = t.centroid;
}
Triangle::Triangle(initializer_list<initializer_list<float>> Points){
	for(initializer_list<float> p:Points){
		points.append(Point(p));
	}
	ox=0;oy=0;oz=0;
	Point ab = points[1]-points[0];
	Point ac = points[2]-points[0];
	float x = (ac.y*ab.z-ab.y*ac.z)/2;
	float y = (ac.x*ab.z-ab.x*ac.z)/2;
	float z = (ac.y*ab.x-ab.y*ac.x)/2;
	float cx = (points[0].x+points[1].x+points[2].x)/3;
	float cy = (points[0].y+points[1].y+points[2].y)/3;
	float cz = (points[0].z+points[1].z+points[2].z)/3;
	Point c({x,y,z},{ox+cx,oy+cy,oz+cz});
	centroid = c;
}
Triangle::Triangle(initializer_list<initializer_list<float>> Points,initializer_list<float> origin){
		for(initializer_list<float> p:Points){
		points.append(Point(p,origin));
	}
	list<float> ori = origin;
	ox = ori[0];
	oy = ori[1];
	oz = ori[2];
	ori.clear();
	Point ab = points[1]-points[0];
	Point ac = points[2]-points[0];
	float x = (ac.y*ab.z-ab.y*ac.z)/2;
	float y = (ac.x*ab.z-ab.x*ac.z)/2;
	float z = (ac.y*ab.x-ab.y*ac.x)/2;
	float cx = (points[0].x+points[1].x+points[2].x)/3;
	float cy = (points[0].y+points[1].y+points[2].y)/3;
	float cz = (points[0].z+points[1].z+points[2].z)/3;
	Point c({x,y,z},{ox+cx,oy+cy,oz+cz});
	centroid = c;
}
void Triangle::draw(GWindow& window, float Fov, float camDist) {
    // Manually project the three points of the triangle
    int px[3], py[3];
    float oDepth = oz + camDist;
    float originX = window.w/2 + (ox*Fov/oDepth);
    float originY = window.h/2 + (oy*Fov/oDepth);
    for(int i = 0; i < 3; i++) {
        float zDepth = points[i].z + camDist;
        if (zDepth > 0.1f) {
            px[i] = originX + (points[i].x * Fov) / zDepth;
            py[i] = originY + (points[i].y * Fov) / zDepth;
        }
    }
    // Draw the 3 lines of the triangle explicitly
    window.drawLine(px[0], py[0], px[1], py[1], 2, "blue");
    window.drawLine(px[1], py[1], px[2], py[2], 2, "blue");
    window.drawLine(px[2], py[2], px[0], py[0], 2, "blue");
}
float Triangle::area(){
	float x2 = centroid.x * centroid.x;
	float y2 = centroid.y * centroid.y;
	float z2 = centroid.z * centroid.z;
	return pow(x2+y2+z2,0.5);
}
void G3D::init(float FeildOfView,float cameraDist){
	fov = FeildOfView;
	camDist = cameraDist;
	window.init("Graphics area");
}
void G3D::add(Point& point){
	points.append(point);
}
void G3D::add(std::initializer_list<float> pos,std::initializer_list<std::initializer_list<float>> neighs){
	Point p(pos);
	for (std::initializer_list<float> val: neighs){
		p.neighbours.append(new Point(val));
	}
	points.append(p);
}
void G3D::add(std::initializer_list<float> position,std::initializer_list<float> origin,std::initializer_list<std::initializer_list<float>> neighbours){
		Point p(position,origin);
	for (std::initializer_list<float> val: neighbours){
		p.neighbours.append(new Point(val));
	}
	points.append(p);
}
void G3D::add(Triangle& t){
	triangles.append(t);
}
void G3D::add(initializer_list<initializer_list<float>> points){
	triangles.append(Triangle(points));
}
void G3D::add(initializer_list<initializer_list<float>> points,initializer_list<float> origin){
	triangles.append(Triangle(points,origin));
}		
void G3D::draw() {
    int xactual, yactual;
 
    window.clear();
    //draw the axes
    window.drawLine(window.w/2,0,window.w/2,window.h,4,"red");
    window.drawLine(0,window.h/2,window.w,window.h/2,4,"red");
    for(Point& point : points) { 
    	point.draw(window,fov,camDist);
     }
     for(Triangle& t : triangles){
     	t.draw(window,fov,camDist);
     }
    window.draw_screen();
    window.delay(16); // Aim for ~60fps instead of 200ms delay
}
void G3D::quit(){ window.quit();}
bool G3D::running(){return window.running;}
void G3D::rotate(float a,float b,float c){
	for(Point& point: points){
		rot(&point,a,b,c);
		for(Point* p : point.neighbours){
			rot(p,a,b,c);
		}
	}
	for(Triangle tri: triangles){
		for(Point p: tri.points){
			rot(&p,a,b,c);
			rot(p.neighbours[0],a,b,c);
		}
	}
}
void G3D::rotateQ(float angle, Point& axis) {
    for(Point& point : points) { // Use Point& to modify the original
        rotQ(&point, angle, axis.x, axis.y, axis.z);
        for(Point* p : point.neighbours) {
            rotQ(p, angle, axis.x, axis.y, axis.z);
        }
    }
    for(Triangle& tri: triangles){
		for(Point& p: tri.points){
			rotQ(&p,angle,axis.x,axis.y,axis.z);
			rotQ(p.neighbours[0],angle,axis.x,axis.y,axis.z);
		}
	}
}
