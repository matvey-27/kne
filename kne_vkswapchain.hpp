#pragma once

#include "kne_window.hpp"
#include "kne_vkcore.hpp"

#include <vulkan/vulkan.h>
#include <vector>

namespace kne {

    struct SwapChainSupportDetails {
        VkSurfaceCapabilitiesKHR capabilities;
        std::vector<VkSurfaceFormatKHR> formats;
        std::vector<VkPresentModeKHR> presentModes;
    };

    struct KneVkSwapChainConfig {
        KneWindow *kneWindow;
        KneVkCore *kneVkCore;
    };
    
    class KneVkSwapChain{
        public:
            
            KneVkSwapChain(KneVkSwapChainConfig kneVkSwapChainConfig);
            KneVkSwapChain(KneVkCore *kneVkCore, KneWindow *kneWindow);
            ~KneVkSwapChain();

            VkFormat& getLinkSwapChainImageFormat() { return swapChainImageFormat; };
            
       
            static SwapChainSupportDetails querySwapChainSupport(VkPhysicalDevice device, VkSurfaceKHR &surface);
        private:
            void init();        

            KneVkCore *kneVkCore;        
            KneWindow *kneWindow;

            VkPhysicalDevice &physicalDevice;
            VkDevice &device;
            VkSurfaceKHR &surface;
            
            VkSwapchainKHR swapChain;
            std::vector<VkImage> swapChainImages;
            VkFormat swapChainImageFormat;
            VkExtent2D swapChainExtent;
            std::vector<VkImageView> swapChainImageViews;
        
            void createSwapChain();
            SwapChainSupportDetails querySwapChainSupport(VkPhysicalDevice device);
            VkSurfaceFormatKHR chooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& availableFormats);
            VkPresentModeKHR chooseSwapPresentMode(const std::vector<VkPresentModeKHR>& availablePresentModes);

    };
}
