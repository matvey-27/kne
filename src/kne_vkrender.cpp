#include <stdexcept>
#include <vector>

#include <vulkan/vulkan.h>

#include "kne_vkrender.hpp"

namespace kne
{

    KneVkRender::KneVkRender(KneVkRenderConfig config)
        : kneWindow(config.kneWindow), framebufferResized(kneWindow->getLinkFrameBufferResized()),
          MAX_FRAMES_IN_FLIGHT(config.MAX_FRAMES_IN_FLIGHT),
          kneVkCore({config.enableValidationLayers, config.applicationName, kneWindow}),
          kneVkSwapChain({kneWindow, &kneVkCore}),
          kneVkPipeline({&kneVkSwapChain, &kneVkCore, "shaders/vert.spv", "shaders/frag.spv"}),
          kneVkBufferManager({&kneVkCore}), kneVkCommandManager({&kneVkCore,
                                                                 &kneVkBufferManager,
                                                                 &kneVkSwapChain,
                                                                 &kneVkPipeline,
                                                                 MAX_FRAMES_IN_FLIGHT}),
          kneVkSyncMenager({&kneVkCore}), device(kneVkCore.getLinkDevice()),
          presentQueue(kneVkCore.getLinkPresentQueue()),
          graphicsQueue(kneVkCore.getLinkGraphicsQueue()),
          swapChain(kneVkSwapChain.getLinkSwapChain()),
          commandBuffers(kneVkCommandManager.getLinkCommandBuffers()),
          imageAvailableSemaphores(kneVkSyncMenager.getLinkImageAvailableSemaphores()),
          renderFinishedSemaphores(kneVkSyncMenager.getLinkRenderFinishedSemaphores()),
          inFlightFences(kneVkSyncMenager.getLinkInFlightFences())
    {
        kneVkSwapChain.createFramebuffers(kneVkPipeline.getLinkRenderPass());
    };

    KneVkRender::~KneVkRender()
    {
        kneWindow = nullptr;
    };

    void KneVkRender::drawFrame()
    {
        vkWaitForFences(device, 1, &inFlightFences[currentFrame], VK_TRUE, UINT64_MAX);

        uint32_t imageIndex;
        VkResult result = vkAcquireNextImageKHR(device,
                                                swapChain,
                                                UINT64_MAX,
                                                imageAvailableSemaphores[currentFrame],
                                                VK_NULL_HANDLE,
                                                &imageIndex);

        if (result == VK_ERROR_OUT_OF_DATE_KHR)
        {
            recreateSwapChain();
            return;
        }
        else if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR)
        {
            throw std::runtime_error("failed swapChain image!");
        }

        vkResetFences(device, 1, &inFlightFences[currentFrame]);

        vkResetCommandBuffer(commandBuffers[currentFrame], 0);
        kneVkCommandManager.recordCommandBuffer(commandBuffers[currentFrame], imageIndex);

        VkSubmitInfo submitInfo{};
        submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;

        VkSemaphore waitSemaphores[] = {imageAvailableSemaphores[currentFrame]};
        VkPipelineStageFlags waitStages[] = {VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT};
        submitInfo.waitSemaphoreCount = 1;
        submitInfo.pWaitSemaphores = waitSemaphores;
        submitInfo.pWaitDstStageMask = waitStages;

        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers = &commandBuffers[currentFrame];

        VkSemaphore signalSemaphores[] = {renderFinishedSemaphores[currentFrame]};
        submitInfo.signalSemaphoreCount = 1;
        submitInfo.pSignalSemaphores = signalSemaphores;

        if (vkQueueSubmit(graphicsQueue, 1, &submitInfo, inFlightFences[currentFrame]) !=
            VK_SUCCESS)
        {
            throw std::runtime_error("failed to submit draw command buffer!");
        }

        VkPresentInfoKHR presentInfo{};
        presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;

        presentInfo.waitSemaphoreCount = 1;
        presentInfo.pWaitSemaphores = signalSemaphores;

        VkSwapchainKHR swapChains[] = {swapChain};
        presentInfo.swapchainCount = 1;
        presentInfo.pSwapchains = swapChains;

        presentInfo.pImageIndices = &imageIndex;

        result = vkQueuePresentKHR(presentQueue, &presentInfo);

        if (result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR || framebufferResized)
        {
            framebufferResized = false;
            recreateSwapChain();
        }
        else if (result != VK_SUCCESS)
        {
            throw std::runtime_error("failed to present swap chain image!");
        }

        currentFrame = (currentFrame + 1) % MAX_FRAMES_IN_FLIGHT;
    }

    void KneVkRender::recreateSwapChain()
    {
        int width = 0, height = 0;
        kneWindow->getFramebufferSize(width, height);
        while (width == 0 || height == 0)
        {
            kneWindow->getFramebufferSize(width, height);
            kneWindow->waitEvents();
        }

        kneVkCore.deviceWaitIdle();

        kneVkSwapChain.cleanup();
        kneVkSwapChain.createSwapChain();
        kneVkSwapChain.createImageViews();
        kneVkSwapChain.createFramebuffers(kneVkPipeline.getLinkRenderPass());

        kneVkCommandManager.updateSwapchainResources();
    }
} // namespace kne
