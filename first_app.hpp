#pragma once

#include "kne_devices.hpp"
#include "kne_window.hpp"
#include "kne_pipeline.hpp"

namespace kne {

class FirstApp {
    public:
        static constexpr int WIDTH = 800;
        static constexpr int HEIGHT = 600;
    
        KneDevicesConfig config;
        inline FirstApp() {
            config.enableValidationLayers = true;
            config.applicationName = "fires app";
            config.extensions = kneWindow.getExtensions();
        }

        void run();

    private:
        KneWindow kneWindow {WIDTH, HEIGHT, "first_app"};
        KnePipeline knePipeline {"shaders/vert.spv", "shaders/frag.spv"};
        KneDevices kneDevices {config};
};

}
