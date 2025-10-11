#pragma once

#include <vulkan/vulkan.h>

#include <string>
#include <vector>

namespace kne{
    struct KnePipelineConfig{
        VkDevice &device;
        std::string vertFilepath;
        std::string fragFilepath;
    };

    class KnePipeline{
    public:
        KnePipeline(KnePipelineConfig config);

    private:
        KnePipelineConfig config;
        static std::vector<char> readFile(const std::string& filepath);

        void createGraphicsPipeline(const std::string& vertFilepath, const std::string& fragFilepath);

        VkShaderModule createShaderModule(const std::vector<char>& code);

};
}
