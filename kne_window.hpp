#pragma once

#include <cstdint>
#include <vector>
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <vulkan/vulkan.h>

#include <string>

namespace kne {

    class KneWindow{
    public:
        KneWindow(int w, int h, std::string name);
        ~KneWindow();

        bool getClose();

        std::vector<const char*> getExtensions();
        void createWindowSurface(VkInstance instance, VkSurfaceKHR *surface);

    private:
        void initWindow();

        uint32_t extensionCount = 0;
        const char** extensions;

        const int width;
        const int height; 

        std::string windowsName;
        GLFWwindow* window;
    };

}
