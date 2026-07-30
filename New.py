import pygame
import Engine as e
import Menus as m

scalex = 1 
window = e.Window(scalex)

menu = m.Menu(window,wall="l")

def add(input):
    window.loadObjects(input)
    window.input_name = input
def remove(self,event_type):
    if event_type == "shortpress":
        window.deleteObject(window.input_name)

menu.addChild("Shape name","txt",add)
menu.addChild("Remove","btn",remove)

def external_event(event):
    menu.event_handler(event)

def customDraw(eng):
    menu.draw(eng)

window.mainLoop(customDraw, external_event)
