#include "3D_graph.h"
#include <cmath>

// Define the global variables here
std::map<std::string, uint32_t> colors = {
    {"red",    0xFFFF0000},
    {"blue",   0xFF0000FF},
    {"green",  0xFF00FF00},
    {"yellow", 0xFFFFFF00},
    {"white",  0xFFFFFFFF}
};

int screenWidth = 0;
int screenHeight = 0;
int scaleX = 1000;
int scaleY = 400;

// --- DRAWING FUNCTION LOGIC ---
void drawCustomGraphics(gWin* win) {
    if (!win) return;

    // Draw central white grid axes
    win->drawLine({0, -(float)scaleY}, {0, (float)scaleY}, "white", 4, false);
    win->drawLine({-(float)scaleX, 0}, {(float)scaleX, 0}, "white", 4, false);
    
    // Draw 4 color squares in the quadrants
    win->drawSquare({-100, 0}, 100, "red", false);
    win->drawSquare({0, -100}, 100, "blue", false);
    win->drawSquare({0, 0}, 100, "green", false);
    win->drawSquare({-100, -100}, 100, "yellow", false);
    
    // Draw an overlapping mixed-color square in the center
    win->drawSquare({-50, -50}, 100, "white", true);
}

void mainEngineLoop(gWin* win) {
    while (win->isRunning) {
        win->clearPixelBuffer(0xFF000022);
        win->handleEvents();              
        drawCustomGraphics(win);
        win->presentToScreen();           
    }
}

void cleanupEngine(gWin* win) {
    if (win->pixelBufferTexture) SDL_DestroyTexture(win->pixelBufferTexture);
    if (win->renderer) SDL_DestroyRenderer(win->renderer);
    if (win->window) SDL_DestroyWindow(win->window);
    SDL_Quit();
}

// --- ENGINE INITIALIZATION ---
gWin* initializeEngine() {
    gWin* win = new gWin();
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "SDL Init Failed: " << SDL_GetError() << std::endl;
        delete win;
        return nullptr;
    }

    win->window = SDL_CreateWindow(
        "Graphics Engine",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        0, 0, 
        SDL_WINDOW_FULLSCREEN_DESKTOP | SDL_WINDOW_SHOWN
    );
    if (!win->window) {
        std::cerr << "Window Creation Failed: " << SDL_GetError() << std::endl;
        SDL_Quit();
        delete win;
        return nullptr;
    }

    SDL_GetWindowSize(win->window, &screenWidth, &screenHeight);
    if (screenWidth <= 0 || screenHeight <= 0) {
        screenWidth = 1280;
        screenHeight = 720;
    }

    win->renderer = SDL_CreateRenderer(win->window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!win->renderer) {
        std::cerr << "Renderer Creation Failed: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(win->window);
        SDL_Quit();
        delete win;
        return nullptr;
    }

    win->pixelBufferTexture = SDL_CreateTexture(
        win->renderer,
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        screenWidth, screenHeight
    );
    if (!win->pixelBufferTexture) {
        std::cerr << "Texture Creation Failed: " << SDL_GetError() << std::endl;
        SDL_DestroyRenderer(win->renderer);
        SDL_DestroyWindow(win->window);
        SDL_Quit();
        delete win;
        return nullptr;
    }

    win->pixels.resize(screenWidth * screenHeight, 0xFF000000);
    return win;
}

void gWin::handleEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            isRunning = false;
        }
        if (event.type == SDL_KEYDOWN) {
            if (event.key.keysym.sym == SDLK_ESCAPE) {
                isRunning = false;
            }
        }
    }
}

void gWin::clearPixelBuffer(uint32_t color) {
    size_t totalPixels = pixels.size();
    for (size_t i = 0; i < totalPixels; ++i) {
        pixels[i] = color;
    }
}

void gWin::presentToScreen() {
    SDL_UpdateTexture(pixelBufferTexture, NULL, pixels.data(), screenWidth * sizeof(uint32_t));
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, pixelBufferTexture, NULL, NULL);
    SDL_RenderPresent(renderer);
}

void gWin::drawSquare(point start, int height, const std::string& color_name, bool mix) {
    uint32_t color = colors[color_name];
    int startPixelX = screenWidth / 2 + (int)((screenWidth * start.x) / (2 * scaleX));
    int startPixelY = screenHeight / 2 + (int)((screenHeight * start.y) / (2 * scaleY));
    int endPixelX = screenWidth / 2 + (int)((screenWidth * (start.x + height)) / (2 * scaleX));
    int endPixelY = screenHeight / 2 + (int)((screenHeight * (start.y + height)) / (2 * scaleY));
    
    if (startPixelX > endPixelX) std::swap(startPixelX, endPixelX);
    if (startPixelY > endPixelY) std::swap(startPixelY, endPixelY);
    
    for (int x = startPixelX; x <= endPixelX; x++) {
        for (int y = startPixelY; y <= endPixelY; y++) {
            if (x >= 0 && x < screenWidth && y >= 0 && y < screenHeight) {
                uint32_t current = pixels[y * screenWidth + x];
                uint32_t newcolor;
                if (mix) {
                    uint8_t a1 = (color >> 24) & 0xFF;
                    uint8_t r1 = (color >> 16) & 0xFF;
                    uint8_t g1 = (color >> 8) & 0xFF;
                    uint8_t b1 = color & 0xFF;

                    uint8_t a2 = (current >> 24) & 0xFF;
                    uint8_t r2 = (current >> 16) & 0xFF;
                    uint8_t g2 = (current >> 8) & 0xFF;
                    uint8_t b2 = current & 0xFF;

                    uint8_t a_mix = (a1 + a2) / 2;
                    uint8_t r_mix = (uint8_t)sqrt((r1 * r1 + r2 * r2) / 2);
                    uint8_t g_mix = (uint8_t)sqrt((g1 * g1 + g2 * g2) / 2);
                    uint8_t b_mix = (uint8_t)sqrt((b1 * b1 + b2 * b2) / 2);

                    newcolor = (a_mix << 24) | (r_mix << 16) | (g_mix << 8) | b_mix;
                } else { 
                    newcolor = color;
                }
                pixels[y * screenWidth + x] = newcolor;
            }
        }
    }
}

void gWin::drawLine(point start, point end, const std::string& color, int thickness, bool mix) {
    float x1 = start.x;
    float y1 = -start.y;
    float x2 = end.x;
    float y2 = -end.y;

    float dx = x2 - x1;
    float dy = y2 - y1;

    if (std::abs(dx) >= std::abs(dy)) {
        if (x1 > x2) {
            std::swap(x1, x2);
            std::swap(y1, y2);
        }
        
        float m = (x2 == x1) ? 0 : (y2 - y1) / (x2 - x1);
        
        for (float x = x1; x <= x2; x++) {
            float y = y1 + m * (x - x1);
            drawSquare({x - thickness / 2.0f, y - thickness / 2.0f}, thickness, color, mix);
        }
    } else {
        if (y1 > y2) {
            std::swap(x1, x2);
            std::swap(y1, y2);
        }
        
        float m = (y2 == y1) ? 0 : (x2 - x1) / (y2 - y1);
        
        for (float y = y1; y <= y2; y++) {
            float x = x1 + m * (y - y1);
            drawSquare({x - thickness / 2.0f, y - thickness / 2.0f}, thickness, color, mix);
        }
    }
}
