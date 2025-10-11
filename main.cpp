#include "kne_devices.hpp"
#include "kne_window.hpp"
#include "kne_pipeline.hpp"

#include <iostream>

using namespace kne;

int main(){

    static constexpr int WIDTH = 800;
    static constexpr int HEIGHT = 600;
    
    KneWindow kneWindow {WIDTH, HEIGHT, "first_app"};
     
    // pipeLineConfig.vertFilepath = "shaders/vert.spv";
    // pipeLineConfig.fragFilepath = "shaders/frag.spv";

    KneDevicesConfig kneDevicesConfig;
    kneDevicesConfig.kneWindow = &kneWindow;
    kneDevicesConfig.applicationName = "main app";
    kneDevicesConfig.enableValidationLayers = 1;
    KneDevices kneDevices {kneDevicesConfig};

    KnePipelineConfig knePipelineConfig{
        kneDevices.getLinkToDevice(),
        kneDevices.getLinkToSwapChainImageFormat(),
        "shaders/vert.spv",
        "shaders/frag.spv",
    };
    KnePipeline knePipeline{knePipelineConfig};

    for (auto a : kneDevicesConfig.kneWindow->extensions)
        std::cout << a << "\n";
    

    while(!kneWindow.getClose()){
        
    } 
}
