#include "graphics"
#include <SDL2/SDL.h>
#include  <SDL2/SDL_image.h>
#include <string>

int main(int argc, char *argv[])
{
	GWindow win;
	if(!win.init("Hello")) return 1;
	while(win.running){
		win.clear();
		win.setBackgroundColor("red");
		win.fillRect(0,0,win.w/2,win.h/2,"white",0,"black");
		win.unlock();
		win.draw_screen();
		win.delay(100);
	}
	win.quit();
	return 0;
}