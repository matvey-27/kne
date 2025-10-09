#include "kne_devices.hpp"
#include "kne_window.hpp"
#include "kne_pipeline.hpp"

#include <iostream>

using namespace kne;

int main(){

    static constexpr int WIDTH = 800;
    static constexpr int HEIGHT = 600;
    
    KneWindow kneWindow {WIDTH, HEIGHT, "first_app"};
    KnePipeline knePipeline {"shaders/vert.spv", "shaders/frag.spv"};

    KneDevicesConfig config;
    config.kneWindow = &kneWindow;
    config.applicationName = "main app";
    config.enableValidationLayers = 1;


    KneDevices kneDevices {config};

    for (auto a : config.kneWindow->extensions)
        std::cout << a << "\n";
    while(!kneWindow.getClose()){
            // main цикл :)
    } 
}
