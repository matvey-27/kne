#pragma once

#include "kne_vkcore.hpp"
#include "kne_vkswapchain.hpp"

#include <vulkan/vulkan.h>

#include <string>
#include <vector>
#include <vulkan/vulkan_core.h>

namespace kne{
    struct KnePipelineConfig{
        KneVkSwapChain *kneSwapChain;
        KneVkCore *kneVkCore;
        std::string vertFilepath;
        std::string fragFilepath;
    };

    class KnePipeline{
        public:
            KnePipeline(KnePipelineConfig config);
            ~KnePipeline();

            inline VkRenderPass& getLinkRenderPass() { return renderPass; }
            inline VkPipeline& getLinkGraphicsPipeline() { return graphicsPipeline; }

        private:
            KnePipelineConfig config;
            VkDevice &device;
            VkFormat &swapChainImageFormat;

            VkPipelineLayout pipelineLayout;
            VkRenderPass renderPass;
            VkPipeline graphicsPipeline;

            static std::vector<char> readFile(const std::string& filepath);
            VkShaderModule createShaderModule(const std::vector<char>& code, VkDevice &device);
            void createGraphicsPipeline(VkDevice &device);
            void createRenderPass(VkDevice &device, VkFormat &swapChainImageFormat);
    };
}
