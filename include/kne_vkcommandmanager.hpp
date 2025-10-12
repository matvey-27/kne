#pragma once

#include "kne_vkpipeline.hpp"
#include "kne_vkcore.hpp"
#include "kne_vkswapchain.hpp"

#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>

namespace kne{

    struct KneCommandManagerConfig {
        KneVkCore *kneVkCore;
        KneVkSwapChain *kneVkSwapChain;
        KneVkPipeline *kneVkPipeline;
    };
    
    class KneCommandManager{
        public:
            KneCommandManager(KneCommandManagerConfig config);
            ~KneCommandManager();
            inline VkCommandBuffer& getLinkCommandBuffer() { return commandBuffer; };

            void recordCommandBuffer(VkCommandBuffer commandBuffer, uint32_t imageIndex);

        private:       
            KneVkCore &kneVkCore;
            VkDevice &device;
            VkPhysicalDevice &physicalDevice;
            VkExtent2D &swapChainExtent;
            std::vector<VkFramebuffer> &swapChainFramebuffers;
            VkRenderPass &renderPass;
            VkPipeline &graphicsPipeline;

            VkCommandPool commandPool;
            VkCommandBuffer commandBuffer;

            void createCommandPool();
            void createCommandBuffer();
    };
    
}
