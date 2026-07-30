import pygame
import Engine as e
import Menus as m

class Engine:
    def __init__(self):
        self.window = e.Window(scalex=1)
        self.menu = m.Menu(self.window)
        self.menu.addChild("Add cube","btn",action=self.addCube)
        self.menu.addChild("Add sphere","btn",action=self.addSphere)
        self.menu.addChild("Add pyramid","btn",action=self.addPyramid)
        self.menu.addChild("Add cylinder","btn",action=self.addCylinder)
        self.menu.addChild("Remove last","btn",action=self.removeObject)
        self.X_bar = m.Slider(50,50,min_val=-1.0,max_val=1.0,initial_val=0.0,action=self.changeX)
        self.Y_bar = m.Slider(50,150,min_val=-self.window.scaley,
        max_val=self.window.scaley,initial_val=0.0,action=self.changeY)
        self.Z_bar = m.Slider(50,250,min_val=0.5,max_val=8.0,initial_val=6.0,action=self.changeZ)
        
        self.objects = []
        
        self.currentObj = None
    def addCube(self,btn,action):
        if action=="shortpress"   :
            self.objects.append("Cube")  
            self.currentObj = self.window.loadObjects("Cube",oz=6)
    def addSphere(self,btn,action):
        if action=="shortpress"   :
            self.objects.append("Sphere")  
            self.currentObj = self.window.loadObjects("Sphere",oz=6)
    def addPyramid(self,btn,action):
        if action=="shortpress"   :
            self.objects.append("Pyramid")  
            self.currentObj = self.window.loadObjects("Pyramid",oz=6)
    def addCylinder(self,btn,action):
        if action=="shortpress"   :
            self.objects.append("Cylinder")  
            self.currentObj = self.window.loadObjects("Cylinder",oz=6)
    def removeObject(self,btn,action):
        if len(self.objects)!=0 and action=="shortpress" :
            name = self.objects.pop()     
            self.window.deleteObject(name)
            if self.window.objects:
                last_key = list(self.window.objects.keys())[-1]
                self.currentObj = self.window.objects[last_key]
            else:
                self.currentObj = None
    def changeX(self,pos):
        if self.currentObj:
            self.currentObj.teleport(x=pos)    
    def changeY(self,pos):
        if self.currentObj:
            self.currentObj.teleport(y=pos)    
    def changeZ(self,pos):
        if self.currentObj:
            self.currentObj.teleport(z=pos)    
    def external_events(self,event):
        self.menu.event_handler(event)
        self.X_bar.event_handler(event)
        self.Y_bar.event_handler(event)
        self.Z_bar.event_handler(event)
        
    def custom_draw(self,eng):
        self.X_bar.draw(eng) 
        self.Y_bar.draw(eng)
        self.Z_bar.draw(eng)
        self.menu.draw(eng)  
    def Run(self):
        self.window.mainLoop(self.custom_draw,self.external_events)
        
if __name__=="__main__":
    app = Engine()
    app.Run()
  