import Engine as e
import Menus as m
class Chunk:
    def __init__(self,grid_x,grid_y,size_x=8,size_y=8,size_z=8):
        self.g_x,self.g_y = grid_x,grid_y