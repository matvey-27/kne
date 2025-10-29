#include "kne_vksyncmanager.hpp"

namespace kne{
    
    KneVkSyncMenager::KneVkSyncMenager(KneVkSyncMenagerConfig config) : device(config.kneVkCore->getLinkDevice()) {
        if(config.kneVkCore == nullptr){
            throw std::runtime_error("KneVkCore error -> kneVkCore not init");
        }
        createSyncObjects();
    }

    KneVkSyncMenager::~KneVkSyncMenager(){
        vkDestroySemaphore(device, imageAvailableSemaphore, nullptr);
        vkDestroySemaphore(device, renderFinishedSemaphore, nullptr);
        vkDestroyFence(device, inFlightFence, nullptr);

    }

    void KneVkSyncMenager::createSyncObjects() {
        VkSemaphoreCreateInfo semaphoreInfo{};
        semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
        
        VkFenceCreateInfo fenceInfo{};
        fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
        fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

        if (vkCreateSemaphore(device, &semaphoreInfo, nullptr, &imageAvailableSemaphore) != VK_SUCCESS ||
            vkCreateSemaphore(device, &semaphoreInfo, nullptr, &renderFinishedSemaphore) != VK_SUCCESS ||
            vkCreateFence(device, &fenceInfo, nullptr, &inFlightFence) != VK_SUCCESS) {
            throw std::runtime_error("failed to create semaphores!");
        }

    }

}
