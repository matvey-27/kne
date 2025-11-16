#pragma once

#include "kne_vkcore.hpp"
#include "kne_window.hpp"

#include <vector>
#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>

namespace kne_vulkan
{

    struct SwapChainSupportDetails
    {
            VkSurfaceCapabilitiesKHR capabilities;
            std::vector<VkSurfaceFormatKHR> formats;
            std::vector<VkPresentModeKHR> presentModes;
    };

    struct KneVkSwapChainConfig
    {
            kne::KneWindow* kneWindow;
            KneVkCore* kneVkCore;
    };

    class KneVkSwapChain
    {
        public:
            KneVkSwapChain(KneVkSwapChainConfig kneVkSwapChainConfig);
            KneVkSwapChain(KneVkCore* kneVkCore, kne::KneWindow* kneWindow);
            ~KneVkSwapChain();

            void cleanup();

            inline VkSwapchainKHR& getLinkSwapChain() { return swapChain; };
            inline VkFormat& getLinkSwapChainImageFormat() { return swapChainImageFormat; };
            inline VkExtent2D& getLinkSwapChainExtent() { return swapChainExtent; }
            inline std::vector<VkFramebuffer>& getLinkSwapChainFramebuffers()
            {
                return swapChainFramebuffers;
            };

            static SwapChainSupportDetails querySwapChainSupport(VkPhysicalDevice device,
                                                                 VkSurfaceKHR& surface);
            void createFramebuffers(VkRenderPass& renderPass);
            void createSwapChain();
            void createImageViews();

        private:
            void init();

            KneVkCore* kneVkCore;
            kne::KneWindow* kneWindow;

            VkPhysicalDevice& physicalDevice;
            VkDevice& device;
            VkSurfaceKHR& surface;

            VkSwapchainKHR swapChain;
            std::vector<VkImage> swapChainImages;
            VkFormat swapChainImageFormat;
            VkExtent2D swapChainExtent;
            std::vector<VkImageView> swapChainImageViews;
            std::vector<VkFramebuffer> swapChainFramebuffers;

            SwapChainSupportDetails querySwapChainSupport(VkPhysicalDevice device);
            VkSurfaceFormatKHR
            chooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& availableFormats);
            VkPresentModeKHR
            chooseSwapPresentMode(const std::vector<VkPresentModeKHR>& availablePresentModes);
    };
} // namespace kne_vulkan
