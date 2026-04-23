#ifndef GRAPHICS3D_H
#define GRAPHICS3D_H
#include "helper/list"
#include "helper/graphics"
class Point {
	public:
		float x,y,z;
		float ox,oy,oz;
		list<Point*> neighbours;
		Point();
		Point(const Point& p);
		Point(std::initializer_list<float> pos);
		Point(std::initializer_list<float> pos,std::initializer_list<float> origin);
		void operator =(const Point& p);
		bool operator==(const Point& p) const;
        bool operator!=(const Point& p) const;
		Point operator -(Point& p);
		void add_neigh(initializer_list<float> a);
		void add_neigh(Point& p);
		void draw(GWindow& window,float FOV, float camDist);
};
class Triangle{
	public:
		list<Point> points;
		float ox,oy,oz;
		Point centroid;
		Triangle();
		Triangle(Triangle& t);
		Triangle(initializer_list<initializer_list<float>> points);
		Triangle(initializer_list<initializer_list<float>> points,initializer_list<float> origin);
		void draw(GWindow& window,float Fov,float camDist);
		float area();
};
class G3D{
	private:
		float fov,camDist;
		list<Point> points;
		list<Triangle> triangles;
		GWindow window;
	public :
		void init(float FeildOfView,float cameraDist);
		void add(Point& point);
		void add(std::initializer_list<float> position,std::initializer_list<std::initializer_list<float>> neighbours);
		void add(
		std::initializer_list<float> position,std::initializer_list<float> origin,std::initializer_list<std::initializer_list<float>> neighbours);
		void add(Triangle& t);
		void add(initializer_list<initializer_list<float>> points);
		void add(initializer_list<initializer_list<float>> points,initializer_list<float> origin);
		bool running();
		void rotate(float a,float b,float c);
		void rotateQ(float angle,Point& axis);
		void draw();
		void quit();
};
#include "3D_graph.cpp"
#endif