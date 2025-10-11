#include "kne_window.hpp"

#include <GLFW/glfw3.h>

#include <iostream>
#include <stdexcept>
#include <vector>
#include <limits>
#include <algorithm>

namespace kne {
    VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(
        VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
        VkDebugUtilsMessageTypeFlagsEXT messageType,
        const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
        void* pUserData) {

        if (messageSeverity >= VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT) {
            std::cerr << "Validation Layer (Minimal): " << pCallbackData->pMessage << std::endl;
        }

        return VK_FALSE;
    }

    KneWindow::KneWindow(int w, int h, std::string name) : width(w), height(h), windowsName(name) {
        initWindow();

        uint32_t extensionCount = 0;
        const char** extensions;
        extensions = glfwGetRequiredInstanceExtensions(&extensionCount);

        std::vector<const char*> extensions_out(extensions, extensions + extensionCount);
        this->extensions = extensions_out;
        
    }

    KneWindow::~KneWindow(){
        glfwDestroyWindow(window);
        glfwTerminate();
    }

    bool KneWindow::getClose(){
        return glfwWindowShouldClose(window);
    }

    void KneWindow::createWindowSurface(VkInstance instance, VkSurfaceKHR &surface) {
        if (glfwCreateWindowSurface(instance, window, nullptr, &surface) != VK_SUCCESS) {
            throw std::runtime_error("failed to create window surface!");
        }
    }

    VkExtent2D KneWindow::chooseSwapExtent(const VkSurfaceCapabilitiesKHR& capabilities) {
        if (capabilities.currentExtent.width != std::numeric_limits<uint32_t>::max()) {
            return capabilities.currentExtent;
        } else {
            int width, height;
            glfwGetFramebufferSize(window, &width, &height);

            VkExtent2D actualExtent = {
                static_cast<uint32_t>(width),
                static_cast<uint32_t>(height)
            };

            actualExtent.width = std::clamp(actualExtent.width, capabilities.minImageExtent.width, capabilities.maxImageExtent.width);
            actualExtent.height = std::clamp(actualExtent.height, capabilities.minImageExtent.height, capabilities.maxImageExtent.height);

            return actualExtent;
        }
    }

    void KneWindow::initWindow(){
        if(glfwInit() == GLFW_FALSE){
            throw std::runtime_error("error glfw_init");
        };
        
        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
        glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
        
        window = glfwCreateWindow(width, height, windowsName.c_str(), nullptr, nullptr);
        if (window == nullptr){
            throw std::runtime_error("error create glfw_window");
        }
    }
}
