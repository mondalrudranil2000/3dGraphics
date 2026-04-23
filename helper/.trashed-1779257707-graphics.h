#ifndef GRAPHICS_H
#define GRAPHICS_H
#include <SDL2/SDL.h>
#include <string>
class GWindow{
	private:
		SDL_Window* window;
		SDL_Renderer* render;
	public:
		GWindow();
		~GWindow();
		bool init(std::string Title);
		void drawScreen();
		void delay(int del);
		void quit();
		const SDL_Renderer* renderer() const ;
		const SDL_Window* Window() const;
};
#endif