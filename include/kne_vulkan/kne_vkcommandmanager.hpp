#pragma once

#include "kne_vkbuffermanager.hpp"
#include "kne_vkcore.hpp"
#include "kne_vkpipeline.hpp"
#include "kne_vkswapchain.hpp"

#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>

namespace kne_vulkan
{

    struct KneCommandManagerConfig
    {
            KneVkCore* kneVkCore;
            KneVkBufferManager* kneVkBufferManager;
            KneVkSwapChain* kneVkSwapChain;

            KneVkPipeline* kneVkPipeline;
            const int MAX_FRAMES_IN_FLIGHT = 2;
    };

    class KneCommandManager
    {
        public:
            KneCommandManager(KneCommandManagerConfig config);
            ~KneCommandManager();
            inline std::vector<VkCommandBuffer>& getLinkCommandBuffers() { return commandBuffers; };

            void updateSwapchainResources();
            void recordCommandBuffer(VkCommandBuffer commandBuffer, uint32_t imageIndex);

        private:
            const int MAX_FRAMES_IN_FLIGHT;

            KneVkCore& kneVkCore;
            VkDevice& device;
            VkPhysicalDevice& physicalDevice;
            KneVkSwapChain& kneVkSwapChain;
            VkExtent2D& swapChainExtent;
            std::vector<VkFramebuffer>& swapChainFramebuffers;
            VkRenderPass& renderPass;
            VkPipeline& graphicsPipeline;
            VkBuffer& vertexBuffer;

            VkCommandPool commandPool;
            std::vector<VkCommandBuffer> commandBuffers;

            std::vector<VkSemaphore> imageAvailableSemaphores;
            std::vector<VkSemaphore> renderFinishedSemaphores;
            std::vector<VkFence> inFlightFences;

            void createCommandPool();
            void createCommandBuffer();
    };

} // namespace kne_vulkan
