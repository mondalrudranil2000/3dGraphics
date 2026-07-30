import pygame
import Engine as e
def scaleFactor(Colour,scale):
    return tuple(max(0,min(255,int(scale*c))) for c in Colour)
class Button:
    def __init__(self,x,y,name="",
    font="Arial",font_size=28,bold=True,bgColor=e.color.RED,
    border=8,border_color=None,height=40,width=100,hold_time=800,
    action=None):
        self.name = name
        self.font = pygame.font.SysFont(font,font_size,bold=bold)
        self.border = border
        self.bColor = bgColor if border_color is None else border_color
        self.bg = bgColor
        self.btn_rect = pygame.Rect(x,y,width,height)
        self.hold_time = hold_time #milli seconds for long press
        self.pressed = False
        self.longpress = False
        self.press_time = 0
        self.action = action if action is not None else default_func # function on button events
    def draw(self,eng):
        """ Draw a button with a border """
        bg = scaleFactor(self.bg,0.7) if self.pressed else self.bg
        pygame.draw.rect(eng.screen,bg,self.btn_rect,border_radius=8) # actual button
        pygame.draw.rect(eng.screen,self.bColor,self.btn_rect,self.border,border_radius=8) # button border
        
        if self.font and self.name :
            text_srfc = self.font.render(self.name,True,e.color.WHITE)
            text_rect = text_srfc.get_rect(center=self.btn_rect.center)
            eng.screen.blit(text_srfc,text_rect)
            
    def default_func(self,event_type): # default function of a button
        printf(f"Pressed {self.name} button doing a {event_type}")
                
    def event_handler(self,event):
        """ Basic button events that can be used in other clases """
        currentTime = pygame.time.get_ticks()
        action = "none"
        if event.type == pygame.MOUSEBUTTONDOWN:
            if self.btn_rect.collidepoint(event.pos):
                if not self.pressed:
                    self.press_time = currentTime
                    self.pressed = True
                    self.longpress = False
                action = "press"
        elif event.type == pygame.MOUSEBUTTONUP:
            if self.pressed:
                self.pressed = False
                if self.longpress :
                    action = "longpress"
                else :
                    action = "shortpress"   
        self.action(self,action)
    def holding(self):
        return self.pressed  
    def holdingLongPress(self):
        """ Continous looping function to check for button holding without blocking"""
        currentTime = pygame.time.get_ticks()    
        if currentTime - self.press_time >= self.hold_time and self.pressed :
            if not self.longpress:
                self.longpress = True
            return True
        return False

class Slider:
    def __init__(self, x, y, width=300, height=20, min_val=0.0, max_val=1.0, initial_val=0.5, 
                 label="", font="Arial", font_size=20, track_color=e.color.DARK_BLUE, 
                 handle_color=e.color.RED, action=None):
        
        self.x = x
        self.y = y
        self.width = width
        self.height = height
        self.min_val = min_val
        self.max_val = max_val
        self.value = initial_val
        self.label = label
        
        self.track_color = track_color
        self.handle_color = handle_color
        self.action = action  # Function to call when value changes: action(value)
        
        self.font = pygame.font.SysFont(font, font_size)
        
        # Track rectangle
        self.rect = pygame.Rect(x, y + height // 4, width, height // 2)
        
        # Handle dimensions
        self.handle_radius = height
        self.dragging = False
        
        # Set initial handle position
        self.update_handle_from_value()

    def update_handle_from_value(self):
        """ Calculates handle X position from current value """
        norm = (self.value - self.min_val) / (self.max_val - self.min_val)
        self.handle_x = self.x + int(norm * self.width)

    def update_value_from_handle(self, mouse_x):
        """ Clamps handle X position and maps it back to slider value """
        # Clamp handle to track limits
        self.handle_x = max(self.x, min(mouse_x, self.x + self.width))
        
        # Convert pixel offset back to normalized range
        norm = (self.handle_x - self.x) / self.width
        new_val = self.min_val + norm * (self.max_val - self.min_val)
        
        # Only fire callback if value actually changed
        if new_val != self.value:
            self.value = new_val
            if self.action:
                self.action(self.value)

    def draw(self, eng):
        """ Draw track, handle, and text label """
        # 1. Draw track bar
        pygame.draw.rect(eng.screen, self.track_color, self.rect, border_radius=4)
        
        # 2. Draw slider handle (circle)
        handle_center = (self.handle_x, self.y + self.height // 2)
        pygame.draw.circle(eng.screen, self.handle_color, handle_center, self.handle_radius)
        pygame.draw.circle(eng.screen, e.color.WHITE, handle_center, self.handle_radius, width=2)

        # 3. Draw text label & value display
        if self.label and self.font:
            val_str = f"{self.label}: {self.value:.2f}"
            text_srfc = self.font.render(val_str, True, e.color.WHITE)
            eng.screen.blit(text_srfc, (self.x, self.y - 25))

    def event_handler(self, event):
        """ Processes slide/touch events """
        if event.type == pygame.MOUSEBUTTONDOWN:
            handle_rect = pygame.Rect(
                self.handle_x - self.handle_radius,
                self.y - self.handle_radius // 2,
                self.handle_radius * 2,
                self.handle_radius * 2
            )
            # Check if touch landed on handle OR directly on the track
            if handle_rect.collidepoint(event.pos) or self.rect.collidepoint(event.pos):
                self.dragging = True
                self.update_value_from_handle(event.pos[0])

        elif event.type == pygame.MOUSEMOTION:
            if self.dragging:
                self.update_value_from_handle(event.pos[0])

        elif event.type == pygame.MOUSEBUTTONUP:
            if self.dragging:
                self.dragging = False

class TextInput:
    def __init__(self, x, y, width=300, height=50, placeholder="Enter text...", 
                 font="Arial", font_size=24, bg_color=e.color.DARK_BLUE, 
                 active_color=e.color.RED, text_color=e.color.WHITE, action=None):
        
        self.rect = pygame.Rect(x, y, width, height)
        self.placeholder = placeholder
        self.text = ""
        self.active = False
        
        self.bg_color = bg_color
        self.active_color = active_color
        self.text_color = text_color
        
        self.font = pygame.font.SysFont(font, font_size)
        self.action = action  # Action callback when user hits Enter / Done: action(self.text)

    def draw(self, eng):
        """ Draw the text box with focus border and active input text """
        # Draw background fill
        pygame.draw.rect(eng.screen, self.bg_color, self.rect, border_radius=6)
        
        # Draw border (highlighted if active/focused)
        border_col = self.active_color if self.active else e.color.WHITE
        pygame.draw.rect(eng.screen, border_col, self.rect, width=3, border_radius=6)
        
        # Determine text or placeholder to render
        if self.text:
            display_text = self.text
            render_color = self.text_color
        else:
            display_text = self.placeholder
            # Slightly dimmed color for placeholder
            render_color = (150, 150, 150)
            
        text_surface = self.font.render(display_text, True, render_color)
        
        # Clip text inside box if it grows too long
        text_rect = text_surface.get_rect(midleft=(self.rect.x + 10, self.rect.centery))
        eng.screen.set_clip(self.rect.inflate(-10,-10))
        eng.screen.blit(text_surface, text_rect)
        eng.screen.set_clip(None) # Reset clip area

    def event_handler(self, event):
        """ Handles touch focus, mobile keyboard toggling, and typing events """
        
        # 1. Handle touch / mouse click
        if event.type == pygame.MOUSEBUTTONDOWN:
            if self.rect.collidepoint(event.pos):
                if not self.active:
                    self.active = True
                    # TRIGGER MOBILE KEYBOARD TO POP UP
                    pygame.key.start_text_input()
            else:
                if self.active:
                    self.active = False
                    # DISMISS MOBILE KEYBOARD
                    pygame.key.stop_text_input()

        # 2. Handle actual text input (Letters, numbers, symbols)
        elif event.type == pygame.TEXTINPUT and self.active:
            self.text += event.text

        # 3. Handle special control keys (Backspace, Return)
        elif event.type == pygame.KEYDOWN and self.active:
            if event.key == pygame.K_BACKSPACE:
                self.text = self.text[:-1]
            elif event.key == pygame.K_RETURN:
                self.active = False
                pygame.key.stop_text_input()
                if self.action:
                    self.action(self.text)
                                                                                
def toggle(self, action_type):
    if action_type == "shortpress":
        menu = self.reference
        # Move menu in graph space, move button in screen pixels
        move_graph_x = menu.menu_graph_width
        move_pixel_x = menu.width
        
        if menu.mode == "l":
            if menu.retracted:
                menu.mRect.translate(dx=move_graph_x) # Slide out to screen left
                self.btn_rect.x += move_pixel_x
                menu.retracted = False
            else:    
                menu.mRect.translate(dx=-move_graph_x) # Retract back off-screen left
                self.btn_rect.x -= move_pixel_x
                menu.retracted = True
        elif menu.mode == "r":
            if menu.retracted:
                menu.mRect.translate(dx=-move_graph_x) # Slide out to screen right
                self.btn_rect.x -= move_pixel_x
                menu.retracted = False
            else:    
                menu.mRect.translate(dx=move_graph_x) # Retract back off-screen left
                self.btn_rect.x += move_pixel_x
                menu.retracted = True

class Menu:
    def __init__(self, engine, width=500, height=500, bgColor=e.color.GREY,
    element_color=e.color.LIGHT_GREY, wall="l",padding=20):
        self.retracted = True
        self.mode = wall
        self.width = width
        self.padding = padding
        border = scaleFactor(bgColor, 1.5)     
        self.element_color = element_color   
        
        # Calculate menu width directly in 3D graph space
        self.menu_graph_width = (width / engine.screen_width) * (2 * engine.scalex)        
        if wall == "l":
            self.rBtn = Button(0, 0, "Retract", bgColor=bgColor,
                               border_color=border, action=toggle, height=80, width=80)            
            # Left edge off-screen = (-scalex - graph_width)
            # Right edge off-screen = -scalex
            left_x = -engine.scalex - self.menu_graph_width
            right_x = -engine.scalex
            
            self.mRect = e.Plane([
                (left_x, engine.scaley, 0),
                (right_x, engine.scaley, 0),
                (right_x, -engine.scaley, 0),
                (left_x, -engine.scaley, 0)
            ], bgColor, ox=0, oy=0, oz=0.9)  # Kept ox=0 to avoid double offset
            
        elif wall == "r":
            self.rBtn = Button(engine.screen_width - 100, 0, "Retract", bgColor=bgColor,
                               border_color=border, action=toggle, height=80, width=80)
            
            # Left edge off-screen = scalex
            # Right edge off-screen = (scalex + graph_width)
            left_x = engine.scalex 
            right_x = engine.scalex + self.menu_graph_width 
            
            self.mRect = e.Plane([
                (left_x, engine.scaley, 0),
                (right_x, engine.scaley, 0),
                (right_x, -engine.scaley, 0),
                (left_x, -engine.scaley, 0)
            ], bgColor, ox=0, oy=0, oz=0.9)
        
        self.left_x = left_x
        self.right_x = right_x
        self.elements = []
        self.currentY = 100
        self.rBtn.reference = self
    def draw(self,eng):
        if not self.retracted:
            self.mRect.draw(eng)
            for elm in self.elements:
                elm.draw(eng)
        self.rBtn.draw(eng)                          
    def event_handler(self,event):
        self.rBtn.event_handler(event)    
        if not self.retracted:
            for elm in self.elements :
                elm.event_handler(event)                                                                                      
    def addChild(self,child,type,action=None):
        height = 50
        if type == "btn":
            elm = Button(self.left_x+100,self.currentY,name=child,bgColor=self.element_color,
            height=height,width=self.width-200,action=action)
        elif type == "txt":
            elm = TextInput(self.left_x+100,self.currentY,placeholder=child,bg_color=self.element_color,
            height=height,width=self.width-200,action=action) 
        self.elements.append(elm)
        self.currentY += height + self.padding
                                                                                                                                                                                                                                                    