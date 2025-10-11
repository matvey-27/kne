#pragma once

#include <vulkan/vulkan.h>

#include <string>
#include <vector>
#include <vulkan/vulkan_core.h>

namespace kne{
    struct KnePipelineConfig{
        VkDevice &device;
        VkFormat &swapChainImageFormat;
        std::string vertFilepath;
        std::string fragFilepath;
    };

    class KnePipeline{
    public:
        KnePipeline(KnePipelineConfig config);
        ~KnePipeline();

    private:
        KnePipelineConfig config;
        VkPipelineLayout pipelineLayout;
        VkRenderPass renderPass;

        static std::vector<char> readFile(const std::string& filepath);
        VkShaderModule createShaderModule(const std::vector<char>& code, VkDevice &device);
        void createGraphicsPipeline(VkDevice &device);
        void createRenderPass(VkDevice &device, VkFormat &swapChainImageFormat);
    };
}
