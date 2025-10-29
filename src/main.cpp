#include "kne_window.hpp"
#include "kne_vkcore.hpp"
#include "kne_vkswapchain.hpp"
#include "kne_vkpipeline.hpp"
#include "kne_vkcommandmanager.hpp"
#include "kne_vksyncmanager.hpp"

using namespace kne;

int main(){

    static constexpr int WIDTH = 800;
    static constexpr int HEIGHT = 600;
    
    KneWindow kneWindow {WIDTH, HEIGHT, "first_app"};

     
    KneVkCoreConfig kneVkCoreConfig {
        true,
        "first app",
        &kneWindow
    };
    KneVkCore kneVkCore {kneVkCoreConfig};

    KneVkSwapChainConfig kneVkSwapChainConfig{
        &kneWindow,
        &kneVkCore
    };
    KneVkSwapChain kneVkSwapChain {kneVkSwapChainConfig};

    KneVkPipelineConfig KneVkPipelineConfig{
        &kneVkSwapChain,
        &kneVkCore,
        "shaders/vert.spv",
        "shaders/frag.spv",
    };
    KneVkPipeline KneVkPipeline{KneVkPipelineConfig};

    kneVkSwapChain.createFramebuffers(KneVkPipeline.getLinkRenderPass());
    
    KneCommandManagerConfig kneCommandManegerConfig{
        &kneVkCore,
        &kneVkSwapChain,
        &KneVkPipeline
    };
    KneCommandManager kneVkCommandManager {kneCommandManegerConfig};
    
    KneVkSyncMenagerConfig kneVkSyncManegare{
        &kneVkCore
    };
    KneVkSyncMenager kneVkSyncMenager {kneVkSyncManegare};

    auto device = kneVkCore.getLinkDevice();
    auto presentQueue = kneVkCore.getLinkPresentQueue();
    auto graphicsQueue = kneVkCore.getLinkGraphicsQueue();
    auto swapChain = kneVkSwapChain.getLinkSwapChain();
    auto commandBuffer = kneVkCommandManager.getLinkCommandBuffer();
    VkSemaphore& imageAvailableSemaphore = kneVkSyncMenager.getLinkImageAvailableSemaphore();
    VkSemaphore& renderFinishedSemaphore = kneVkSyncMenager.getLinkRenderFinishedSemaphore();
    VkFence& inFlightFence = kneVkSyncMenager.getLineInFlightFence();

    while(!kneWindow.getClose()){
        glfwPollEvents();
        vkWaitForFences(device, 1, &inFlightFence, VK_TRUE, UINT64_MAX);
        vkResetFences(device, 1, &inFlightFence);

        uint32_t imageIndex;
        vkAcquireNextImageKHR(device, swapChain, UINT64_MAX, imageAvailableSemaphore, VK_NULL_HANDLE, &imageIndex);

        vkResetCommandBuffer(commandBuffer, /*VkCommandBufferResetFlagBits*/ 0);
        kneVkCommandManager.recordCommandBuffer(commandBuffer, imageIndex);

        VkSubmitInfo submitInfo{};
        submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;

        VkSemaphore waitSemaphores[] = {imageAvailableSemaphore};
        VkPipelineStageFlags waitStages[] = {VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT};
        submitInfo.waitSemaphoreCount = 1;
        submitInfo.pWaitSemaphores = waitSemaphores;
        submitInfo.pWaitDstStageMask = waitStages;

        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers = &commandBuffer;

        VkSemaphore signalSemaphores[] = {renderFinishedSemaphore};
        submitInfo.signalSemaphoreCount = 1;
        submitInfo.pSignalSemaphores = signalSemaphores;

        if (vkQueueSubmit(graphicsQueue, 1, &submitInfo, inFlightFence) != VK_SUCCESS) {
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

        vkQueuePresentKHR(presentQueue, &presentInfo);
    } 
}
