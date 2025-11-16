#pragma once

#include "kne_vkcore.hpp"

#include <vulkan/vulkan.h>

namespace kne_vulkan
{

    struct KneVkSyncMenagerConfig
    {
            KneVkCore* kneVkCore;
            const int MAX_FRAMES_IN_FLIGHT = 2;
    };

    class KneVkSyncMenager
    {
        public:
            KneVkSyncMenager(KneVkSyncMenagerConfig config);
            ~KneVkSyncMenager();

            inline std::vector<VkSemaphore>& getLinkImageAvailableSemaphores()
            {
                return imageAvailableSemaphores;
            };
            inline std::vector<VkSemaphore>& getLinkRenderFinishedSemaphores()
            {
                return renderFinishedSemaphores;
            };
            inline std::vector<VkFence>& getLinkInFlightFences() { return inFlightFences; };

        private:
            const int MAX_FRAMES_IN_FLIGHT;

            VkDevice& device;
            std::vector<VkSemaphore> imageAvailableSemaphores;
            std::vector<VkSemaphore> renderFinishedSemaphores;
            std::vector<VkFence> inFlightFences;

            void createSyncObjects();
    };

} // namespace kne_vulkan
