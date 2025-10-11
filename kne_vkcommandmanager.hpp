#pragma once

#include "kne_pipeline.hpp"
#include "kne_vkcore.hpp"
#include "kne_vkswapchain.hpp"

#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>

namespace kne{

    struct KneCommandManagerConfig {
        KneVkCore *kneVkCore;
        KneVkSwapChain *kneVkSwapChain;
        KnePipeline *kneVkPipeline;
    };
    
    class KneCommandManager{
        public:
            KneCommandManager(KneCommandManagerConfig config);
            ~KneCommandManager();

        // private:       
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
            void recordCommandBuffer(VkCommandBuffer commandBuffer, uint32_t imageIndex);
    };
    
}
