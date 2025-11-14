#pragma once

#include "kne_vkcore.hpp"
#include "kne_vkswapchain.hpp"

#include <vulkan/vulkan.h>
#include <glm/glm.hpp>

#include <string>
#include <vector>
#include <array>

namespace kne{

    struct Vertex {
        glm::vec2 pos;
        glm::vec3 color;

        static std::array<VkVertexInputAttributeDescription, 2> getAttributeDescriptions();
        static VkVertexInputBindingDescription getBindingDescription();
    }; 
    const std::vector<Vertex> vertices = {
        {{0.0f, -0.5f}, {1.0f, 0.0f, 0.0f}},
        {{0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}},
        {{-0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}}
    };

    struct KneVkPipelineConfig{
        KneVkSwapChain *kneSwapChain;
        KneVkCore *kneVkCore;
        std::string vertFilepath;
        std::string fragFilepath;
    };

    class KneVkPipeline{
        public:
            KneVkPipeline(KneVkPipelineConfig config);
            ~KneVkPipeline();

            inline VkRenderPass& getLinkRenderPass() { return renderPass; }
            inline VkPipeline& getLinkGraphicsPipeline() { return graphicsPipeline; }
            inline VkBuffer& getLinkVertexBuffer() { return vertexBuffer; }
 
        private:
            KneVkPipelineConfig config;
            VkDevice &device;
            VkPhysicalDevice &physicalDevice;
            VkFormat &swapChainImageFormat;

            VkPipelineLayout pipelineLayout;
            VkRenderPass renderPass;
            VkPipeline graphicsPipeline;
            VkBuffer vertexBuffer;
            VkDeviceMemory vertexBufferMemory;

            static std::vector<char> readFile(const std::string& filepath);
            VkShaderModule createShaderModule(const std::vector<char>& code, VkDevice &device);
            void createGraphicsPipeline(VkDevice &device);
            void createRenderPass(VkDevice &device, VkFormat &swapChainImageFormat);
            void createVertexBuffer();
            uint32_t findMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties);
    };
}
