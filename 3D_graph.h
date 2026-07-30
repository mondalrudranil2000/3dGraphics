#ifndef Win_H
#define Win_H

#include <iostream>
#include <vector>
#include <utility>
#include <map>
#include <string>
#include <SDL2/SDL.h>

// Use 'extern' so they are declared, but not defined here
extern std::map<std::string, uint32_t> colors;
extern int screenWidth;
extern int screenHeight;
extern int scaleX;
extern int scaleY;

struct point {
    float x;
    float y;
};

// Global inline lambdas are fine in headers
inline float pos(float y) {
    return scaleY - y;
}

class gWin {
public:
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    SDL_Texture* pixelBufferTexture = nullptr;
    std::vector<uint32_t> pixels;
    bool isRunning = true;

    void handleEvents();
    void clearPixelBuffer(uint32_t color);
    void presentToScreen();
    
    void drawSquare(point start, int height, const std::string& color, bool mix);
    void drawLine(point start, point end, const std::string& color, int thickness, bool mix = false);
};

gWin* initializeEngine();
void drawCustomGraphics(gWin* window);
void mainEngineLoop(gWin* window);
void cleanupEngine(gWin* window);

#endif
