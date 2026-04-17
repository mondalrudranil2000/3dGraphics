#include "graphics.h"
#define PI 3.141592
using namespace std;
//color dictionary 
static const unordered_map<std::string,Uint32> colorDict{
	{"blue",0x0000FFFF},{"red",0xFF0000FF},{"green",0x00FF00FF},
	{"white",0xFFFFFFFF},{"black",0x000000FF},{"grey",0x77777777}
	};
static constexpr uint8_t font8x8[39][8] = {
	    {0x3C,0x66,0x6E,0x76,0x66,0x66,0x3C,0x00}, // 0
	    {0x18,0x38,0x18,0x18,0x18,0x18,0x7E,0x00}, // 1
	    {0x3C,0x66,0x06,0x0C,0x18,0x30,0x7E,0x00}, // 2
	    {0x3C,0x66,0x06,0x1C,0x06,0x66,0x3C,0x00}, // 3
	    {0x0C,0x1C,0x3C,0x6C,0x7E,0x0C,0x0C,0x00}, // 4
	    {0x7E,0x60,0x7C,0x06,0x06,0x66,0x3C,0x00}, // 5
	    {0x1C,0x30,0x60,0x7C,0x66,0x66,0x3C,0x00}, // 6
	    {0x7E,0x06,0x0C,0x18,0x30,0x30,0x30,0x00}, // 7
	    {0x3C,0x66,0x66,0x3C,0x66,0x66,0x3C,0x00}, // 8
	    {0x3C,0x66,0x66,0x3E,0x06,0x0C,0x38,0x00}, // 9
	    {0x18,0x3C,0x66,0x7E,0x66,0x66,0x66,0x00}, // A
	    {0x7C,0x66,0x66,0x7C,0x66,0x66,0x7C,0x00}, // B
	    {0x3C,0x66,0x60,0x60,0x60,0x66,0x3C,0x00}, // C
	    {0x78,0x6C,0x66,0x66,0x66,0x6C,0x78,0x00}, // D
	    {0x7E,0x60,0x60,0x78,0x60,0x60,0x7E,0x00}, // E
	    {0x7E,0x60,0x60,0x78,0x60,0x60,0x60,0x00}, // F
	    {0x3C,0x66,0x60,0x6E,0x66,0x66,0x3C,0x00}, // G
	    {0x66,0x66,0x66,0x7E,0x66,0x66,0x66,0x00}, // H
	    {0x3C,0x18,0x18,0x18,0x18,0x18,0x3C,0x00}, // I
	    {0x1E,0x0C,0x0C,0x0C,0x0C,0x6C,0x38,0x00}, // J
	    {0x66,0x6C,0x78,0x70,0x78,0x6C,0x66,0x00}, // K
	    {0x60,0x60,0x60,0x60,0x60,0x60,0x7E,0x00}, // L
	    {0x63,0x77,0x7F,0x6B,0x63,0x63,0x63,0x00}, // M
	    {0x66,0x76,0x7E,0x7E,0x6E,0x66,0x66,0x00}, // N
	    {0x3C,0x66,0x66,0x66,0x66,0x66,0x3C,0x00}, // O
	    {0x7C,0x66,0x66,0x7C,0x60,0x60,0x60,0x00}, // P
	    {0x3C,0x66,0x66,0x66,0x6E,0x3C,0x0E,0x00}, // Q
	    {0x7C,0x66,0x66,0x7C,0x6C,0x66,0x66,0x00}, // R
	    {0x3C,0x66,0x60,0x3C,0x06,0x66,0x3C,0x00}, // S
	    {0x7E,0x18,0x18,0x18,0x18,0x18,0x18,0x00}, // T
	    {0x66,0x66,0x66,0x66,0x66,0x66,0x3C,0x00}, // U
	    {0x66,0x66,0x66,0x66,0x66,0x3C,0x18,0x00}, // V
	    {0x63,0x63,0x63,0x6B,0x7F,0x77,0x63,0x00}, // W
	    {0x66,0x66,0x3C,0x18,0x3C,0x66,0x66,0x00}, // X
	    {0x66,0x66,0x3C,0x18,0x18,0x18,0x18,0x00}, // Y
	    {0x7E,0x06,0x0C,0x18,0x30,0x60,0x7E,0x00}, // Z
	    {0x00,0x00,0x00,0x00,0x00,0x00,0x3C,0x3C},//_
	    {0x00,0x00,0x00,0x3C,0x3C,0x00,0x00,0x00},//-
	    {0x00,0x18,0x18,0x00,0x00,0x18,0x18,0x00}//:
};
// Function for loading an image to SDL_Texture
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

Sprite::Sprite(){}
Sprite::Sprite(int x,int y,int side,float angle,SDL_Renderer *renderer,const char *path){
			SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "2");
			texture = loadImage(renderer,path);
			if (texture == NULL) throw runtime_error("Texture creation failed");
			//can get size of the actual mobile screen size
			//SDL_GetRendererOutputSize(renderer, &w, &h);	
			int actualWidth, actualHeight;
		    // This function asks the GPU for the texture's real dimensions
		    SDL_QueryTexture(texture, NULL, NULL, &actualWidth, &actualHeight);
		    
		    // Set 'sest' (source) to the full size of the PNG
		    sest.x = 0; 
		    sest.y = 0; 
		    sest.w = actualWidth; 
		    sest.h = actualHeight;
			dest.x = x;
			dest.y = y;
			dest.w = side;
			dest.h = side;
			this->angle = angle;
		}
		Sprite::Sprite(int x,int y,int width,int height,float angle,SDL_Renderer *renderer,const char *path){
			SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "2");
			texture = loadImage(renderer,path);
			if (texture == NULL) throw runtime_error("Texture creation failed");
			//can get size of the actual mobile screen size
			//SDL_GetRendererOutputSize(renderer, &w, &h);	
			int actualWidth, actualHeight;
		    // This function asks the GPU for the texture's real dimensions
		    SDL_QueryTexture(texture, NULL, NULL, &actualWidth, &actualHeight);
		    
		    // Set 'sest' (source) to the full size of the PNG
		    sest.x = 0; 
		    sest.y = 0; 
		    sest.w = actualWidth; 
		    sest.h = actualHeight;
			dest.x = x;
			dest.y = y;
			dest.w = width;
			dest.h = height;
			this->angle =	angle;
		}
		bool Sprite::init(int x,int y,int side,float angle,SDL_Renderer *renderer,const char *path){
			SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "2");
			texture = loadImage(renderer,path);
			if (texture == NULL) return false;
			//can get size of the actual mobile screen size
			//SDL_GetRendererOutputSize(renderer, &w, &h);
			int actualWidth, actualHeight;
		    // This function asks the GPU for the texture's real dimensions
		    SDL_QueryTexture(texture, NULL, NULL, &actualWidth, &actualHeight);
		    
		    // Set 'sest' (source) to the full size of the PNG
		    sest.x = 0; 
		    sest.y = 0; 
		    sest.w = actualWidth; 
		    sest.h = actualHeight;
			
			dest.x = x;
			dest.y = y;
			dest.w = side;
			dest.h = side;
			this->angle=angle;
			return true;
		}
		bool Sprite::init(int x,int y,int width,int height,float angle,SDL_Renderer *renderer,const char *path){
			SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "2");
			texture = loadImage(renderer,path);
			if (texture == NULL) return false;
			//can get size of the actual mobile screen size
			//SDL_GetRendererOutputSize(renderer, &w, &h);
			int actualWidth, actualHeight;
		    // This function asks the GPU for the texture's real dimensions
		    SDL_QueryTexture(texture, NULL, NULL, &actualWidth, &actualHeight);
		    
		    // Set 'sest' (source) to the full size of the PNG
		    sest.x = 0; 
		    sest.y = 0; 
		    sest.w = actualWidth; 
		    sest.h = actualHeight;
			
			dest.x = x;
			dest.y = y;
			dest.w = width;
			dest.h = height;
			this->angle=angle;
			return true;
		}
		bool Sprite::init(int x,int y,int width,int height,float angle,SDL_Renderer *renderer,const std::string path){
			SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "2");
			texture = loadImage(renderer,path.c_str());
			if (texture == NULL) return false;
			//can get size of the actual mobile screen size
			//SDL_GetRendererOutputSize(renderer, &w, &h);
			int actualWidth, actualHeight;
		    // This function asks the GPU for the texture's real dimensions
		    SDL_QueryTexture(texture, NULL, NULL, &actualWidth, &actualHeight);
		    
		    // Set 'sest' (source) to the full size of the PNG
		    sest.x = 0; 
		    sest.y = 0; 
		    sest.w = actualWidth; 
		    sest.h = actualHeight;
			
			dest.x = x;
			dest.y = y;
			dest.w = width;
			dest.h = height;
			this ->angle=angle;
			return true;
		}
		//destructor
	Sprite::~Sprite(){
			if(texture) SDL_DestroyTexture(texture);
		}
	void Sprite::draw(SDL_Renderer *renderer){
			SDL_RenderCopyEx(renderer, texture, &sest, &dest,angle,NULL,SDL_FLIP_NONE);
	}
GWindow::Gwindow(){}
GWindow::~GWindow(){
			if(window) SDL_DestroyWindow(window);
			if(renderer) SDL_DestroyRenderer(renderer);
			SDL_Quit;
		}
bool GWindow::init(std::string Title){
			running = true;
			
			//Wake up SDL
			if (SDL_Init(SDL_INIT_EVERYTHING) != 0)
					{
						fprintf(stderr, "SDL_Init Error: %s\n", SDL_GetError());
						return false;
					}
				//image decoder
			int imgFlags = IMG_INIT_PNG | IMG_INIT_JPG;
		    if (!(IMG_Init(imgFlags) & imgFlags)) {
		        fprintf(stderr, "IMG_Init Error: %s\n", IMG_GetError());
		        return false;
		    }
		    SDL_DisplayMode displayMode;
			if (SDL_GetCurrentDisplayMode(0, &displayMode) == 0) {
			    // These now hold the actual pixel dimensions of the phone screen
			    int screenWidth = displayMode.w;
			    int screenHeight = displayMode.h;
			    h = screenHeight;
			    w = screenWidth;
					//Make window
					window = SDL_CreateWindow(Title.c_str(), SDL_WINDOWPOS_UNDEFINED, 	SDL_WINDOWPOS_UNDEFINED, screenWidth, screenHeight, 0);
					if (window == NULL)
					{
						fprintf(stderr, "SDL_CreateWindow Error: %s\n", SDL_GetError());
						return false;
					}
			}
					renderer = SDL_CreateRenderer(window, -1, 0);
					if (renderer == NULL)
					{
						fprintf(stderr, "SDL_CreateRenderer Error: %s\n", SDL_GetError());
						return false;
					}
					int he,we;
					SDL_GetRendererOutputSize(renderer,&we,&he);
					screenTexture = SDL_CreateTexture(
						renderer,
						SDL_PIXELFORMAT_RGBA8888,
						SDL_TEXTUREACCESS_STREAMING,
						we,he
					);
					SDL_RenderSetLogicalSize(renderer,we,he);
					h = he;
					w = we; 
				return true;
		}
		bool GWindow::init(std::string Title,int width,int height){
			running = true;
			
			//Wake up SDL
			if (SDL_Init(SDL_INIT_EVERYTHING) != 0)
					{
						fprintf(stderr, "SDL_Init Error: %s\n", SDL_GetError());
						return false;
					}
				//image decoder
			int imgFlags = IMG_INIT_PNG | IMG_INIT_JPG;
		    if (!(IMG_Init(imgFlags) & imgFlags)) {
		        fprintf(stderr, "IMG_Init Error: %s\n", IMG_GetError());
		        return false;
		    }
					//Make window
					SDL_DisplayMode displayMode;
			if (SDL_GetCurrentDisplayMode(0, &displayMode) == 0) {
			    // These now hold the actual pixel dimensions of the phone screen
			    int screenWidth = displayMode.w;
			    int screenHeight = displayMode.h;
			    h = screenHeight;
			    w = screenWidth;
					//Make window
					window = SDL_CreateWindow(Title.c_str(), SDL_WINDOWPOS_UNDEFINED, 	SDL_WINDOWPOS_UNDEFINED, screenWidth, screenHeight, 0);
					if (window == NULL)
					{
						fprintf(stderr, "SDL_CreateWindow Error: %s\n", SDL_GetError());
						return false;
					}}
					renderer = SDL_CreateRenderer(window, -1, 0);
					if (renderer == NULL)
					{
						fprintf(stderr, "SDL_CreateRenderer Error: %s\n", SDL_GetError());
						return false;
					}
					int he,we;
					SDL_GetRendererOutputSize(renderer,&we,&he);
					screenTexture = SDL_CreateTexture(
						renderer,
						SDL_PIXELFORMAT_RGBA8888,
						SDL_TEXTUREACCESS_STREAMING,
						width,height
					);
					SDL_RenderSetLogicalSize(renderer,width,height);
					h = height;
					w = width; 
				return true;
		}
	void GWindow::setBackgroundColor(string color){
			Uint32 cl = colorDict[color];
			Uint8 r = (cl >> 24) & 0xFF;
			Uint8 g = (cl >> 16) & 0xFF;
			Uint8 b = (cl >> 8) & 0xFF;
			Uint8 a = cl & 0xFF;
			SDL_SetRenderDrawColor(renderer, r, g, b, a);
		}
		void GWindow::quit(){
			SDL_DestroyWindow(window);
			SDL_Quit();
		}
		void GWindow::clear(){
			SDL_RenderClear(renderer);
			void* pixel;
			int pitch;
			if(SDL_LockTexture(screenTexture,NULL,&pixel,&pitch)==0){
				Uint32* pixelBuff = (Uint32*)pixel;
				for(int i=0;i<w;i++){
					for(int j=0;j<h;j++){
						pixelBuff[j * (pitch/4) + i] = 0x00000000;
					}
				}
			}
		}	
	void GWindow::draw_screen(){
			SDL_UnlockTexture(screenTexture);
			SDL_RenderPresent(renderer);
		}
		void GWindow::delay(int del){
			SDL_Delay(del);
		}
	void GWindow::fillRect(int x,int y,int width,int height,string color,int border,string bcolor){
		void* pixel;
		int pitch;
		if(SDL_LockTexture(screenTexture,NULL,&pixel,&pitch)==0){
			Uint32* pixelBuff = (Uint32*)pixel;
			Uint32 cl = colorDict[color];
			Uint32 bcl = colorDict[bcolor];
			int index;
			for(int i=(-border/2);i<(height+border/2);i++){
				for(int j=-border/2;j<width+border/2;j++){	
					int ac_y = i+y;
					int ac_x = j+x;
					if(ac_y < h && ac_x < w && ac_x>=0 && ac_y >=0){
						index = ac_y * (pitch/4) + ac_x;
						if((i<border/2||i>height-border/2-1) || (j<border/2||j>width-1-border/2)) pixelBuff[index] = bcl;
						else pixelBuff[index] = cl;
					}
				}
			}
		}
		SDL_RenderCopy(renderer,screenTexture,NULL,NULL);
	}
	void GWindow::drawRect(int x,int y,int width,int height,int border,string bcolor){
		void* pixel;
		int pitch;
		if(SDL_LockTexture(screenTexture,NULL,&pixel,&pitch)==0){
			Uint32* pixelBuff = (Uint32*)pixel;
			Uint32 bcl = colorDict[bcolor];
			int index;
			for(int i=(-border/2);i<(height+border/2);i++){
				for(int j=-border/2;j<width+border/2;j++){	
					int ac_y = i+y;
					int ac_x = j+x;
					if(ac_y < h && ac_x < w && ac_y >=0 && ac_x >=0){
						index = ac_y * (pitch/4) + ac_x;
						if((i<border/2||i>height-border/2-1) || (j<border/2||j>width-1-border/2)) pixelBuff[index] = bcl;
						else continue;
					}
				}
			}
		}
		SDL_RenderCopy(renderer,screenTexture,NULL,NULL);
	}
	void GWindow::fillCircle(int x,int y,int radius,string color,int border,string bcolor){
		void* pixel;
		int pitch;
		if(SDL_LockTexture(screenTexture,NULL,&pixel,&pitch)==0){
			Uint32* pixelBuff = (Uint32*)pixel;
			Uint32 cl = colorDict[color];
			Uint32 bcl = colorDict[bcolor];
			int index;
			float dist;
			for (int i = (-radius-border/2); i <= (radius+border/2); i++) {
			    for (int j = -radius-border/2; j <= radius+border/2; j++) {
			        // If the distance from center is less than radius
			        int ac_y = y+i;
			        int ac_x = x+j;
			        dist = sqrt((i*i) + (j*j));
			        if(ac_y < h && ac_x < w && ac_y >=0 &&ac_x >=0){
				        index = ac_y * (pitch / 4) + ac_x;
				        if(dist < radius+border/2 and dist >= radius - border/2){
				        	pixelBuff[index] = bcl;
				        }
				        if (dist >= 0 && dist <radius - border/2) {
				            pixelBuff[index] = cl;
				        }
			        }
			    }
			}
		}
		SDL_RenderCopy(renderer,screenTexture,NULL,NULL);
	}
	void GWindow::drawCircle(int x,int y,int radius,int border,string bcolor){
		void* pixel;
		int pitch;
		if(SDL_LockTexture(screenTexture,NULL,&pixel,&pitch)==0){
			Uint32* pixelBuff = (Uint32*)pixel;
			Uint32 bcl = colorDict[bcolor];
			border ;
			int index;
			int dist;
			for (int i = (-radius-border/2); i <= (radius+border/2); i++) {
			    for (int j = -radius-border/2; j <= radius+border/2; j++) {
			        // If the distance from center is less than radius
			        int ac_y = y+i;
			        int ac_x = x+j;
			        dist = sqrt((i*i) + (j*j));
			        if(ac_y < h && ac_x < w && ac_y>=0 && ac_x >=0){
				        index = ac_y * (pitch / 4) + ac_x;
				        if(dist <  radius + border/2 and dist >= radius- border/2 ){
				        	pixelBuff[index] = bcl;
				        }
			        }
			    }
			}
		}
		SDL_RenderCopy(renderer,screenTexture,NULL,NULL);
	}
	void GWindow::drawLine(int start_x,int start_y,int end_x,int end_y,int thickness,string color){
		void* pixel;
		int pitch;
		if(SDL_LockTexture(screenTexture,NULL,&pixel,&pitch)==0){
			Uint32* pixelBuff = (Uint32*)pixel;
			Uint32 cl = colorDict[color];
			int index;
			int dx = end_x - start_x;
			int dy = end_y - start_y;
			if(dx == 0){
				if(start_y>end_y){
					int t = end_y;
					end_y = start_y;
					start_y = t;
				}
				for(int i=0;i<dy;i++){
					int ac_y = start_y + i;
					for(int j=-thickness/2-1;j<thickness/2;j++){
						int ac_x = start_x + j;
						if(ac_y < h && ac_x < w && ac_y >=0 && ac_x >=0){
							index = ac_y * (pitch/4) + ac_x;
							pixelBuff[index] = cl;
						}
					}
				}
			}
			else{
				float m = (float)dy/(float)dx;
				if(dx < 0){
					int tx = start_x;
					int ty = start_y;
					start_x = end_x;
					start_y = end_y;
					end_x = tx;
					end_y = ty;
				}
				for(int i=0;i<abs(dx);i++){
					int ac_y = start_y + i * m ;
					int ac_x = start_x + i;
					for(int j=(-thickness/2-1);j<(thickness/2);j++){
						int ac = ac_y + j;
						if(ac < h && ac_x < w && ac>=0 && ac_x >=0){
							index = ac * (pitch/4) + ac_x;
							pixelBuff[index] = cl;
						}
					}
				}
			}
		}
		SDL_RenderCopy(renderer,screenTexture,NULL,NULL);
	}
	void GWindow::drawChar(char c,int x,int y,string color,int sc){
		void *pixel;
		int pitch;
		if(SDL_LockTexture(screenTexture,NULL,&pixel,&pitch)==0){
			Uint32* pixelBuff = (Uint32*) pixel;
			int idx = 0;
			Uint32 cl = colorDict[color];
			if(c >= '0' && c<='9') idx = c - '0';
			else if(c >= 'A' && c<= 'Z') idx = c - 'A' + 10;
			else if(c == '_') idx = 36;
			else if(c == '-') idx = 37;
			else if(c == ':') idx = 38;
			else return;
			for(int i=0;i<8;i++){
				for(int j=0;j<8;j++){
					uint8_t row= font8x8[idx][i];
					bool val = (row >> (7-j)) & 1;
					for(int k=0;k<sc;k++){
						for(int l=0;l<sc;l++){
							int id_x = j*sc + l + x;
							int id_y = i*sc + k + y;
							if(id_y >=0 && id_y <h && id_x >=0 && id_x <w && val){
								pixelBuff[ (id_y) * (pitch/4) + id_x] = cl;
							}
						}
					}
				}
			}
			SDL_RenderCopy(renderer,screenTexture,NULL,NULL);
		}
	}
	void GWindow::drawText(string text,int x, int y, string color,int scale){
		int id_x = x;
		int id_y = y;
		for(char c : text){
			if(c == '#'){
				id_y += 8*scale;
				id_x = x;
				continue;
			}
			drawChar(c, id_x, id_y, color, scale);
			id_x += 8*scale;
		}
	}
	template <typename T>
	void GWindow::drawText(string label, T value, int x, int y, string color, int scale){
		drawText(label + to_string(value), x, y, color, scale);
	}