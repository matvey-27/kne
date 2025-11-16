#pragma once

#include "kne_window.hpp"

#include <optional>
#include <string>
#include <vector>
#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>

namespace kne_vulkan
{

    const std::vector<const char*> deviceExtensions = {VK_KHR_SWAPCHAIN_EXTENSION_NAME};
    const std::vector<const char*> validationLayers = {"VK_LAYER_KHRONOS_validation"};

    VkResult CreateDebugUtilsMessengerEXT(VkInstance instance,
                                          const VkDebugUtilsMessengerCreateInfoEXT* pCreateInfo,
                                          const VkAllocationCallbacks* pAllocator,
                                          VkDebugUtilsMessengerEXT* pDebugMessenger);
    void DestroyDebugUtilsMessengerEXT(VkInstance instance,
                                       VkDebugUtilsMessengerEXT debugMessenger,
                                       const VkAllocationCallbacks* pAllocator);

    struct KneVkCoreConfig
    {
            bool enableValidationLayers = false;
            std::string applicationName = "kumori node app";
            kne::KneWindow* kneWindow;
    };

    struct QueueFamilyIndices
    {
            std::optional<uint32_t> graphicsFamily;
            std::optional<uint32_t> presentFamily;

            bool isComplete() { return graphicsFamily.has_value(); }
    };

    class KneVkCore
    {
        public:
            KneVkCore(KneVkCoreConfig config);
            ~KneVkCore();

            inline VkSurfaceKHR& getLinkSurface() { return surface; }
            inline VkPhysicalDevice& getLinkPhysicalDevice() { return physicalDevice; }
            inline VkDevice& getLinkDevice() { return device; }
            inline VkQueue& getLinkGraphicsQueue() { return graphicsQueue; }
            inline VkQueue& getLinkPresentQueue() { return presentQueue; }
            inline void deviceWaitIdle() { vkDeviceWaitIdle(device); }

            QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device);

        private:
            KneVkCoreConfig config;
            VkInstance instance;
            VkSurfaceKHR surface;
            VkPhysicalDevice physicalDevice;
            VkDevice device;
            VkQueue graphicsQueue;
            VkQueue presentQueue;

            void createInstance();
            void createSurface();
            void pickPhysicalDevice();
            int isDeviceSuitableCounts(VkPhysicalDevice device);
            bool checkDeviceExtensionSupport(VkPhysicalDevice device);
            void createLogicalDevice();

            VkDebugUtilsMessengerEXT debugMessenger;
            bool checkValidationLayerSupport();
            void populateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT& createInfo);
            static VKAPI_ATTR VkBool32 VKAPI_CALL
            debugCallback(VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
                          VkDebugUtilsMessageTypeFlagsEXT messageType,
                          const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
                          void* pUserData);
            void setupDebugMessenger();
    };

} // namespace kne_vulkan
