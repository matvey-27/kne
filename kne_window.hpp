#pragma once

#include <vulkan/vulkan_core.h>
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <string>

#include <vulkan/vulkan.h>

namespace kne {
    class KneWindow{
    public:
        KneWindow(int w, int h, std::string name);
        ~KneWindow();
        bool getClose();
        void createWindowSurface(VkInstance instance, VkSurfaceKHR *surface);
    
    private:
        void initWindow();

        const int width;
        const int height;

        std::string windowsName;
        GLFWwindow* window;
    };
}
