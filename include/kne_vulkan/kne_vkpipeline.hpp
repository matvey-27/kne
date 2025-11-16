#pragma once

#include "kne_vkcore.hpp"
#include "kne_vkswapchain.hpp"

#include <glm/glm.hpp>
#include <vulkan/vulkan.h>

#include <array>
#include <string>
#include <vector>

namespace kne_vulkan
{

    struct KneVkPipelineConfig
    {
            KneVkSwapChain* kneSwapChain;
            KneVkCore* kneVkCore;
            std::string vertFilepath;
            std::string fragFilepath;
    };

    class KneVkPipeline
    {
        public:
            KneVkPipeline(KneVkPipelineConfig config);
            ~KneVkPipeline();

            inline VkRenderPass& getLinkRenderPass() { return renderPass; }
            inline VkPipeline& getLinkGraphicsPipeline() { return graphicsPipeline; }

        private:
            KneVkPipelineConfig config;
            VkDevice& device;
            VkPhysicalDevice& physicalDevice;
            VkFormat& swapChainImageFormat;

            VkPipelineLayout pipelineLayout;
            VkRenderPass renderPass;
            VkPipeline graphicsPipeline;

            static std::vector<char> readFile(const std::string& filepath);
            VkShaderModule createShaderModule(const std::vector<char>& code, VkDevice& device);
            void createGraphicsPipeline(VkDevice& device);
            void createRenderPass(VkDevice& device, VkFormat& swapChainImageFormat);
    };
} // namespace kne_vulkan
