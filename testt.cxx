#include "3D_graph.h"
#include <SDL2/SDL.h>
#define pi 3.1413
int main(){
	G3D g;
	g.init(600.0f,600.0f);
	g.add({{100,100,0},{0,-100,0},{-100,100,0}},{-100,-100,100});
	g.add({100,100,0},{{0,0,0}});
	Point x({1,0,0});
	Point y({0,1,0});
	Point z({0,0,1});
	Point axis({1,1,1});
	Point axis2({-1,0,-1});
	while(g.running()){
		g.draw();
		g.rotateQ(pi/100,x);
	}
	g.quit();
	return 0;
}