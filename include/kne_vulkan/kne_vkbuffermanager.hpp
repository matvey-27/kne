#pragma once

#include <array>
#include <vector>

#include <glm/glm.hpp>
#include <vulkan/vulkan.h>

#include "kne_vulkan/kne_vkcore.hpp"

namespace kne_vulkan
{
    struct Vertex
    {
            glm::vec2 pos;
            glm::vec3 color;

            static std::array<VkVertexInputAttributeDescription, 2> getAttributeDescriptions();
            static VkVertexInputBindingDescription getBindingDescription();
    };

    struct UniformBufferObject
    {
            glm::mat4 model;
            glm::mat4 view;
            glm::mat4 proj;
    };

    struct KneVkBufferManagerConfig
    {
            KneVkCore* kneVkCore;
    };

    class KneVkBufferManager
    {
        public:
            KneVkBufferManager(const KneVkBufferManagerConfig& config);
            ~KneVkBufferManager();

            inline VkBuffer& getLinkVertexBuffer() { return vertexBuffer; }

        private:
            VkDevice& device;
            VkPhysicalDevice& physicalDevice;

            VkBuffer vertexBuffer;
            VkDeviceMemory vertexBufferMemory;

            void createVertexBuffer();
            uint32_t findMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties);
    };
} // namespace kne_vulkan
