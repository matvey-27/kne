#include "kne_window.hpp"
#include "kne_vkcore.hpp"
#include "kne_vkswapchain.hpp"
#include "kne_vkpipeline.hpp"
#include "kne_vkcommandmanager.hpp"
#include "kne_vksyncmanager.hpp"

using namespace kne;

int main(){

    const int MAX_FRAMES_IN_FLIGHT = 2;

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
        &KneVkPipeline,
        2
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
    auto commandBuffers = kneVkCommandManager.getLinkCommandBuffers();
    auto imageAvailableSemaphores = kneVkSyncMenager.getLinkImageAvailableSemaphores();
    auto renderFinishedSemaphores = kneVkSyncMenager.getLinkRenderFinishedSemaphores();
    auto inFlightFences = kneVkSyncMenager.getLineInFlightFences();
        
    uint32_t currentFrame = 0;

    while(!kneWindow.getClose()){
        glfwPollEvents();
        vkWaitForFences(device, 1, &inFlightFences[currentFrame], VK_TRUE, UINT64_MAX);
        vkResetFences(device, 1, &inFlightFences[currentFrame]);     

        uint32_t imageIndex;
        vkAcquireNextImageKHR(device, swapChain, UINT64_MAX, imageAvailableSemaphores[currentFrame], VK_NULL_HANDLE, &imageIndex);

        vkResetCommandBuffer(commandBuffers[currentFrame],  0);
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

        if (vkQueueSubmit(graphicsQueue, 1, &submitInfo, inFlightFences[currentFrame]) != VK_SUCCESS) {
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

        currentFrame = (currentFrame + 1) % MAX_FRAMES_IN_FLIGHT;
    } 
}
