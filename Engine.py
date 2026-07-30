import pygame
import sys, math    
import json   
from types import SimpleNamespace

color = SimpleNamespace(
    DARK_BLUE = (20, 35, 60),
    GREY = (80,80,80),
    LIGHT_GREY = (120,120,120),
    RED       = (255, 80, 80),
    GREEN     = (80, 255, 80),
    BLUE      = (80, 80, 255),
    YELLOW    = (255, 220, 80),
    WHITE     = (255, 255, 255),
    BLACK     = (0, 0, 0)
)

eps = 1e-4

class Window:
    def __init__(self,scalex=100,fov=0.9,bgColor=color.BLACK):
        pygame.init()
        self.bgColor = bgColor
        # Setup fullscreen
        screen_info = pygame.display.Info()
        self.screen_width = screen_info.current_w
        self.screen_height = screen_info.current_h
        self.screen = pygame.display.set_mode((self.screen_width, self.screen_height), pygame.FULLSCREEN)
       
        self.scalex = scalex 
        self.scaley = self.screen_height*scalex/self.screen_width
        self.pos = lambda x,y: ((1+x/self.scalex)*self.screen_width/2,(1-y/self.scaley)*self.screen_height/2)
        
        self.fx = self.screen_width/(2*scalex)
        self.fy = self.screen_height/(2*self.scaley)
        
        self.fov = fov
        
        self.objects = dict()
        self.planes = []
        
        cameraVec = (0,0,)
        
        self.clock = pygame.time.Clock()
        self.running = True
    def event_handler(self,external_events):
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                self.running = False
            elif event.type == pygame.KEYDOWN:
                if event.key == pygame.K_ESCAPE:
                    self.running = False
            external_events(event)
    def addObject(self,obj,name=""):
        self.objects[name] = obj
        self.planes.extend(obj.planes)
    def addObjectfromList(self,lst=[([])],name="",ox=0,oy=0,oz=1.0):
        planes = []
        for plane in lst:
            point_lst,color = plane
            pl = Plane(point_lst,color,ox,oy,oz)
            planes.append(pl)
            self.planes.append(pl)
        self.objects[name] = Object(planes,ox,oy,oz)
        return self.objects[name]
    def loadObjects(self, shape_name, name="", filename="shapes.txt", ox=0, oy=0, oz=4.0):
        """
        Reads model data from file and loads it directly into the engine.
        - shape_name: Key in the text file (e.g. 'Cube')
        - name: The dictionary identifier for this object instance inside self.objects
        """
        if name == "":
            name = shape_name  # Fallback to shape_name if no instance name is passed

        try:
            with open(filename, "r") as f:
                data = json.load(f)
                
            if shape_name in data:
                # Get raw model list structure from file
                model_list = data[shape_name] 
                
                # Create and register the object using your existing helper!
                return self.addObjectfromList(model_list, name=name, ox=ox, oy=oy, oz=oz)
            else:
                print(f"Error: Shape '{shape_name}' not found in {filename}")
                return None
                
        except FileNotFoundError:
            print(f"Error: Could not find file '{filename}'")
            return None
    def deleteObject(self,name):
        self.objects.pop(name,None)
        self.planes.clear()
        for name,obj in self.objects.items():
            self.planes.extend(obj.planes)
    def renderObjects(self):
        self.planes.sort(key=lambda plane:plane.get_z_depth(),reverse=True)
        for plane in self.planes:
            x1,y1,z1 = plane.points[0].coords()
            x2,y2,z2 = plane.points[1].coords()
            x3,y3,z3 = plane.points[2].coords()
            p,q,r = x2-x1,y2-y1,z2-z1
            s,t,u = x3-x1,y3-y1,z3-z1
            x = (q*u-r*t)
            y = (r*s - p*u)
            z = (p*t-q*s)
            dot = (x*x1)+(y*y1)+(z*z1)
            if dot>=0 :
                continue
            plane.draw(self)
    def mainLoop(self,customDraw,btn_event):
        pygame.key.stop_text_input()
        while self.running:
            self.screen.fill(self.bgColor)# clear screen
            self.event_handler(btn_event) # handle events
            lines(self) # draw axes
            self.renderObjects()
            customDraw(self) # draw custom things
             #  Update the display
            pygame.display.flip()
            self.clock.tick(60)
        # quit after running is false
        pygame.quit()
        sys.exit()

def lines(eng):
    pygame.draw.line(eng.screen,color.WHITE,(eng.screen_width/2,0),(eng.screen_width/2,eng.screen_height),4)
    pygame.draw.line(eng.screen,color.WHITE,(0,eng.screen_height/2),(eng.screen_width,eng.screen_height/2),4)

class Point:
    def __init__(self, x, y, z=0, color=color.RED, ox=0, oy=0, oz=5.0):
        self.x = x + ox
        self.y = y + oy
        self.z = z + oz
        self.ox, self.oy, self.oz = ox, oy, oz
        self.color = color
    def coords(self):
        return (self.x,self.y,self.z)
    def translate(self,dx=0,dy=0,dz=0):
        self.x+=dx
        self.ox+=dx
        self.y+=dy
        self.oy+=dy
        self.z+=dz
        self.oz+=dz
    def draw(self, eng):
        # Prevent division by zero or negative clipping safely
        safe_z = max(self.z, 0.1) 
        
        # FOV factor determines perspective intensity. 
        # Higher values = flatter/telephoto, Lower values = extreme wide-angle distortion.
        
        # Project uniformly: both x and y are scaled by the SAME perspective ratio
        projected_x = (self.x / safe_z) * eng.fov
        projected_y = (self.y / safe_z) * eng.fov
        
        # Map to physical screen pixels
        x, y = eng.pos(projected_x, projected_y)
        
        # Dynamic point scaling based on depth
        current_fx = eng.fx / safe_z
        current_fy = eng.fy / safe_z
        pygame.draw.rect(eng.screen, self.color, (x - current_fx/2, y - current_fy/2, current_fx, current_fy))

class Vector:
    def __init__(self, x, y, color=color.RED, thickness=2, ox=0, oy=0, arrowhead_size=3):
        self.x, self.y = x + ox, y + oy
        self.ox, self.oy = ox, oy
        self.mag = math.sqrt(math.pow(x, 2) + math.pow(y, 2))
        self.angle = math.atan2(y, x)
        self.color = color
        self.thick = thickness
        self.arrowhead_size = arrowhead_size 
        
    def draw(self, eng):
        # 1. Get the screen positions for the start (origin) and end (tip)[span_0](start_span)[span_0](end_span)
        sx, sy = eng.pos(self.ox, self.oy)
        ex, ey = eng.pos(self.x, self.y)
        
        # 2. Draw the main vector shaft line[span_3](start_span)[span_3](end_span)
        pygame.draw.line(eng.screen, self.color, (sx, sy), (ex, ey), self.thick)
        
        # 3. Calculate the angle of the vector dynamically
        # We recalculate this case the vector rotated or moved
        dx = self.x - self.ox
        dy = self.y - self.oy
        angle = math.atan2(dy, dx)
        
        # 4. Calculate arrowhead wing points
        # The wings point backward from the tip, split at 45-degree angles (pi/4 radians)
        wing_angle1 = angle + math.pi + (math.pi / 4)
        wing_angle2 = angle + math.pi - (math.pi / 4)
        
        # Find the wing tip offsets in graph space
        w1_x = self.x + self.arrowhead_size * math.cos(wing_angle1)
        w1_y = self.y + self.arrowhead_size * math.sin(wing_angle1)
        
        w2_x = self.x + self.arrowhead_size * math.cos(wing_angle2)
        w2_y = self.y + self.arrowhead_size * math.sin(wing_angle2)
        
        w1_screen = eng.pos(w1_x, w1_y)
        w2_screen = eng.pos(w2_x, w2_y)
        
        pygame.draw.line(eng.screen, self.color, (ex, ey), w1_screen, self.thick)
        pygame.draw.line(eng.screen, self.color, (ex, ey), w2_screen, self.thick)

# Inside Engine.py

class Plane:
    def __init__(self, points, color=color.RED, ox=0, oy=0, oz=5.0):
        self.points = []
        self.ox,self.oy,self.oz = ox,oy,oz
        for point in points:
            x, y, z = point
            self.points.append(Point(x, y, z, color, ox, oy, oz))
        self.shifted = self.points[1:] + [self.points[0]]
        self.color = color

    def get_z_depth(self):
        sum = 0
        for point in self.points:
            sum+=point.z
        return sum/len(self.points)
        
    def draw(self, eng):
        screen_vertices = []        
        # 1. Project all 3D points into 2D screen pixels first
        for p in self.points:
            sz = max(p.z, 0.1)
            sx, sy = eng.pos((p.x / sz) * eng.fov, (p.y / sz) * eng.fov)
            screen_vertices.append((sx, sy))
            
        # 2. Fill the inside of the polygon face
        # We create a slightly darker shade for the fill so the wireframe edges pop!
        fill_color = (max(0, self.color[0]-60), max(0, self.color[1]-60), max(0, self.color[2]-60))
        if len(screen_vertices) >= 3: # Must have at least 3 points to fill a shape
            pygame.draw.polygon(eng.screen, fill_color, screen_vertices)
            
        # 3. Draw the wireframe outline on top
        for i in range(len(screen_vertices)):
            start = screen_vertices[i]
            end = screen_vertices[(i + 1) % len(screen_vertices)] # Loops back to the start smoothly
            pygame.draw.line(eng.screen, self.color, start, end, 5)

    def rotateX(self, theta, type="o"):
        for p in self.points:
            rotateX(p, theta, type)
    def rotateY(self, theta, type="o"):
        for p in self.points:
            rotateY(p, theta, type)
    def rotateZ(self, theta, type="o"):
        for p in self.points:
            rotateZ(p, theta, type)
    def translate(self,dx=0,dy=0,dz=0):
        for p in self.points:
            p.translate(dx,dy,dz)
        self.ox+=dx
        self.oy+=dy
        self.oz+=dz
def rotate(p,theta,type="o"):
    if type=="o": # across object origin
        ox,oy = p.x-p.ox, p.y-p.oy
        p.x = ox*math.cos(theta) + oy*math.sin(theta) + p.ox
        p.y = -ox*math.sin(theta) + oy*math.cos(theta) +p.oy
    else : # across screen origin
        ox,oy = p.x, p.y
        p.x = ox*math.cos(theta) + oy*math.sin(theta) 
        p.y = -ox*math.sin(theta) + oy*math.cos(theta) 
        ox,oy = p.ox, p.oy
        p.ox = ox*math.cos(theta) + oy*math.sin(theta) 
        p.oy = -ox*math.sin(theta) + oy*math.cos(theta) 
# Place these at the bottom of Engine.py

def rotateX(obj, theta, type="o"):
    """ Rotate around the X-axis (Pitch) """
    # Choose pivot origin
    oy_pivot = obj.oy if type == "o" else 0
    oz_pivot = obj.oz if type == "o" else 0
    
    y = obj.y - oy_pivot
    z = obj.z - oz_pivot
    
    obj.y = y * math.cos(theta) + z * math.sin(theta) + oy_pivot
    obj.z = -y * math.sin(theta) + z * math.cos(theta) + oz_pivot

def rotateY(obj, theta, type="o"):
    """ Rotate around the Y-axis (Yaw) """
    ox_pivot = obj.ox if type == "o" else 0
    oz_pivot = obj.oz if type == "o" else 0
    
    x = obj.x - ox_pivot
    z = obj.z - oz_pivot
    
    obj.x = x * math.cos(theta) - z * math.sin(theta) + ox_pivot
    obj.z = x * math.sin(theta) + z * math.cos(theta) + oz_pivot

def rotateZ(obj, theta, type="o"):
    """ Rotate around the Z-axis (Roll) """
    ox_pivot = obj.ox if type == "o" else 0
    oy_pivot = obj.oy if type == "o" else 0
    
    x = obj.x - ox_pivot
    y = obj.y - oy_pivot
    
    obj.x = x * math.cos(theta) + y * math.sin(theta) + ox_pivot
    obj.y = -x * math.sin(theta) + y * math.cos(theta) + oy_pivot
    
class Object:
    def __init__(self,planes,ox=0,oy=0,oz=0):
        self.planes = planes 
        self.ox,self.oy,self.oz = ox,oy,oz
    def rotateX(self,theta,type="o"):
        for plane in self.planes:
            plane.rotateX(theta,type)
    def rotateY(self,theta,type="o"):
        for plane in self.planes:
            plane.rotateY(theta,type)
    def rotateZ(self,theta,type="o"):
        for plane in self.planes:
            plane.rotateZ(theta,type)
    def translate(self,dx=0,dy=0,dz=0):
        for plane in self.planes:
            plane.translate(dx,dy,dz)
        self.ox+=dx
        self.oy+=dy
        self.oz+=dz 
    def teleport(self,x=None,y=None,z=None):
        dx = x - self.ox if x is not None else 0
        dy = y - self.oy if y is not None else 0
        dz = z - self.oz if z is not None else 0
        self.translate(dx,dy,dz)        