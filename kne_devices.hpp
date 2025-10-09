#pragma once

#include "kne_window.hpp"


#include <vulkan/vulkan.h>

#include <string>
#include <vector>
#include <optional>

namespace kne {

    VkResult CreateDebugUtilsMessengerEXT(VkInstance instance, const VkDebugUtilsMessengerCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDebugUtilsMessengerEXT* pDebugMessenger);
    void DestroyDebugUtilsMessengerEXT(VkInstance instance, VkDebugUtilsMessengerEXT debugMessenger, const VkAllocationCallbacks* pAllocator);

    struct KneDevicesConfig {
        // ValidationLayers
        bool enableValidationLayers = false;

        // VkApplicationInfo
        std::string applicationName = "kumori node app";

        KneWindow *kneWindow;

    };

    struct QueueFamilyIndices {
        std::optional<uint32_t> graphicsFamily;
        std::optional<uint32_t> presentFamily;

        bool isComplete() {
            return graphicsFamily.has_value();
        }
    };

    class KneDevices{
    public:
        
        KneDevices(KneDevicesConfig config);
        ~KneDevices();

    private:
        KneDevicesConfig config;
        
        VkInstance instance;
        VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
        VkDevice device;

        VkQueue graphicsQueue;
        VkQueue presentQueue;

        VkSurfaceKHR surface;

        void createInstance();

        void pickPhysicalDevice();
        int isDeviceSuitableCounts(VkPhysicalDevice device);
        
        void createLogicalDevice();

        void createSurface();

        QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device);

        VkDebugUtilsMessengerEXT debugMessenger;    
        const std::vector<const char*> validationLayers = {
            "VK_LAYER_KHRONOS_validation"
        };
        bool checkValidationLayerSupport();
        void populateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT& createInfo);    
        static VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(
            VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
            VkDebugUtilsMessageTypeFlagsEXT messageType,
            const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
            void* pUserData);
        void setupDebugMessenger();
    };

}
