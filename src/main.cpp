#include "kne_window.hpp"
#include "kne_vkrender.hpp"

using namespace kne;

int main(){

    KneWindow kneWindow({600, 600, "first tringle"});
    KneVkRender kneVkRender({&kneWindow, true, "app", 2});
        
    while(!kneWindow.getClose()){
        kneWindow.pollEvents();
        kneVkRender.drawFrame();
    }   
}
