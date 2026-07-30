#include "3D_graph.h"
#include "3D_graph.ipp"

int main(int argc, char* argv[]) {
    gWin* win = initializeEngine();
    if (win == nullptr) {
        return -1;
    }
    mainEngineLoop(win);
    cleanupEngine(win);
    
    delete win; // Prevent memory leaks
    return 0;
}
