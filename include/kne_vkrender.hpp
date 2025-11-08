#include <string>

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

            void main_loop();

        private:
            int const MAX_FRAMES_IN_FLIGHT;
            KneWindow *kneWindow;

            KneVkCore kneVkCore;
            KneVkSwapChain kneVkSwapChain;
            KneVkPipeline KneVkPipeline;
            KneCommandManager kneVkCommandManager;
            KneVkSyncMenager kneVkSyncMenager;
    };
}
