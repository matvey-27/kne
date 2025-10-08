#pragma once

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <string>

namespace kne {
    class KneWindows{
        public:
            KneWindows(int w, int h, std::string name);
            ~KneWindows();
            bool getClose();
        
        private:
            void initWindow();

            const int width;
            const int height;

            std::string windowsName;
            GLFWwindow* window;
    };
}
