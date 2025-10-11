#pragma once

#include "kne_vkcore.hpp"

#include <vulkan/vulkan.h>

namespace kne {

struct KneVkSyncMenagerConfig {
    KneVkCore *kneVkCore;
};

class KneVkSyncMenager {
    public:
        KneVkSyncMenager(KneVkSyncMenagerConfig config);
        ~KneVkSyncMenager();

        inline VkSemaphore& getLinkImageAvailableSemaphore() { return imageAvailableSemaphore; };
        inline VkSemaphore& getLinkRenderFinishedSemaphore() { return renderFinishedSemaphore; };
        inline VkFence& getLineInFlightFence() { return inFlightFence; };

    private:
        VkDevice &device;
        VkSemaphore imageAvailableSemaphore;
        VkSemaphore renderFinishedSemaphore;
        VkFence inFlightFence;

        void createSyncObjects();

    };

}
