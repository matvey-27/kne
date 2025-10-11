#include "kne_window.hpp"
#include "kne_vkcore.hpp"
#include "kne_vkswapchain.hpp"
#include "kne_pipeline.hpp"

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

    KnePipelineConfig knePipelineConfig{
        &kneVkSwapChain,
        &kneVkCore,
        "shaders/vert.spv",
        "shaders/frag.spv",
    };
    KnePipeline knePipeline{knePipelineConfig};

    kneVkSwapChain.createFramebuffers(knePipeline.getLinkRenderPass());

    while(!kneWindow.getClose()){
        
    } 
}
