#include "graphics.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <string>
inline SDL_Texture *loadImage(SDL_Renderer *render, const char *path)
{
	SDL_Surface *img = IMG_Load(path);
	if (img == NULL)
	{
		fprintf(stderr, "IMG_Load Error: %s\n", IMG_GetError());
		return NULL;
	}
	SDL_Texture *texture = SDL_CreateTextureFromSurface(render, img);
	SDL_FreeSurface(img);
	if (texture == NULL)
	{
		fprintf(stderr, "SDL_CreateTextureFromSurface Error: %s\n", SDL_GetError());
		return NULL;
	}
	return texture;
}

GWindow::GWindow(){
	window = nullptr;
	render = nullptr;
}
GWindow::~GWindow(){
	quit();
}
bool GWindow::init(std::string Title)
{
	if (SDL_Init(SDL_INIT_EVERYTHING) != 0){
			fprintf(stderr, "SDL_Init Error: %s\n", SDL_GetError());
			return false;
	}
	int imgFlags = IMG_INIT_PNG | IMG_INIT_JPG;
	if (!(IMG_Init(imgFlags) & imgFlags)) {
		  fprintf(stderr, "IMG_Init Error: %s\n", IMG_GetError());
		  return false;
	  }
	
	SDL_DisplayMode displayMode;
	int screenHeight = 600, screenWidth = 800;
	if (SDL_GetCurrentDisplayMode(0, &displayMode) == 0) {
			    // These now hold the actual pixel dimensions of the phone screen
		screenWidth = displayMode.w;
		screenHeight = displayMode.h;
	}	    	    
		//Make window
	window = SDL_CreateWindow(Title.c_str(), SDL_WINDOWPOS_UNDEFINED, 	SDL_WINDOWPOS_UNDEFINED, screenWidth, screenHeight, 0);
	if (!window)
	{
		fprintf(stderr, "SDL_CreateWindow Error: %s\n", SDL_GetError());
		return false;
	}
	render = SDL_CreateRenderer(window, -1, 0);
	if (!render)
		{
			fprintf(stderr, "SDL_CreateRenderer Error: %s\n", SDL_GetError());
			return false;
		}
	
	SDL_RenderSetLogicalSize(render,screenWidth,screenHeight);
	return true;
}
void GWindow::drawScreen(){
				//	SDL_RenderCopyEx(renderer, texture, NULL, &dest,0,NULL,SDL_FLIP_NONE);
					SDL_RenderPresent(render);
}
void GWindow::delay(int del){
					GWindow::drawScreen();
					SDL_Delay(del);
}
void GWindow::quit(){
					if(render) SDL_DestroyRenderer(render);
					if(window) SDL_DestroyWindow(window);
					SDL_Quit();
					render = nullptr;
					window = nullptr;
}

const SDL_Window* GWindow::Window() const{ return window;}
const SDL_Renderer* GWindow::renderer() const{return render;}