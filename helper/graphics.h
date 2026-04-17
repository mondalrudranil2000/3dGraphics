#ifndef GRAPHICS_WINDOW
#define GRAPHICS_WINDOW
#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <unordered_map>
#include <cstring>
#include <string>
#include <type_traits>
#include <cstdint>
#include "list.h"

template <typename F>
struct Position{ int x; int y;};

class Sprite{
	public:
		SDL_Rect dest;
		SDL_Rect sest;
		SDL_Texture *texture;
		float angle;
		Sprite();
		Sprite(int x,int y,int side,float angle,SDL_Renderer *renderer,const char *path);
		Sprite(int x,int y,int width,int height,float angle,SDL_Renderer *renderer,const char *path);
		bool init(int x,int y,int side,float angle,SDL_Renderer *renderer,const char *path);
		bool init(int x,int y,int width,int height,float angle,SDL_Renderer *renderer,const char *path);
		bool init(int x,int y,int width,int height,float angle,SDL_Renderer *renderer,const std::string path);
		~Sprite();
		void draw(SDL_Renderer *renderer);
};
class GWindow{
	private:
		SDL_Window *window;
		SDL_Texture *screenTexture;
		int h, w;
	public:
		SDL_Renderer *renderer;
		bool running;
		GWindow();
		~GWindow();	
		bool init(std::string Title);
		bool init(std::string Title,int width,int height);
		void setBackgroundColor(std::string color);
		void quit();
		void clear();
		void drawScreen();
		void delay(int delay);
		void fillRect(int x,int y,int width,int height,string color,int border,string bcolor);
		void drawRect(int x,int y,int width,int height,int border,string bcolor);
		void fillCircle(int x,int y,int radius,string color,int border,string bcolor);
		void drawCircle(int x,int y,int radius,int border,string bcolor);
		void drawLine(int start_x,int start_y,int end_x,int end_y,int thickness,string color);
		void drawChar(char c,int x,int y,string color,int sc);
		void drawText(string text,int x, int y, string color,int scale);
		template <typename T>
		void drawText(string label, T value, int x, int y, string color, int scale);
};
#endif