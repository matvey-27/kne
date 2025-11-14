#include <vector>
#include <array>
#include <string>

#include <glm/glm.hpp>
#include <vulkan/vulkan.h>

#include "kne_window.hpp"

#include "kne_vkcore.hpp"
#include "kne_vkswapchain.hpp"
#include "kne_vkpipeline.hpp"
#include "kne_vkcommandmanager.hpp"
#include "kne_vksyncmanager.hpp"

namespace kne {
    struct KneVkRenderConfig{
        KneWindow *kneWindow;

        bool enableValidationLayers = false;
        std::string applicationName = "kumori node app";
        int const MAX_FRAMES_IN_FLIGHT = 2;
        
    };

    class KneVkRender{
        public:
            KneVkRender(KneVkRenderConfig config);
            ~KneVkRender();
            
            void drawFrame();

        private:
            int const MAX_FRAMES_IN_FLIGHT;
            KneWindow *kneWindow;

            bool &framebufferResized;
            uint32_t currentFrame = 0;

            KneVkCore kneVkCore;
            KneVkSwapChain kneVkSwapChain;
            KneVkPipeline kneVkPipeline;
            KneCommandManager kneVkCommandManager;
            KneVkSyncMenager kneVkSyncMenager;

            VkDevice &device;
            VkQueue &presentQueue;
            VkQueue &graphicsQueue;        
            VkSwapchainKHR &swapChain; 
            std::vector<VkCommandBuffer> &commandBuffers;        
            std::vector<VkSemaphore> &imageAvailableSemaphores;
            std::vector<VkSemaphore> &renderFinishedSemaphores; 
            std::vector<VkFence> &inFlightFences; 

            void recreateSwapChain();
    };
}
