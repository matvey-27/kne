#pragma once

#include <vector>
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <vulkan/vulkan.h>

#include <string>

namespace kne
{

    class KneWindow
    {
        public:
            KneWindow(int w, int h, std::string name);
            ~KneWindow();

            inline bool& getLinkFrameBufferResized() { return framebufferResized; }
            inline void getFramebufferSize(int& width, int& height)
            {
                glfwGetFramebufferSize(window, &width, &height);
            }
            inline void waitEvents() { glfwWaitEvents(); }
            inline void pollEvents() { glfwPollEvents(); }

            static void framebufferResizeCallback(GLFWwindow* window, int width, int height);

            bool getClose();
            std::vector<const char*> extensions;
            void createWindowSurface(VkInstance instance, VkSurfaceKHR& surface);
            VkExtent2D chooseSwapExtent(const VkSurfaceCapabilitiesKHR& capabilities);

        private:
            void initWindow();

            const int width;
            const int height;

            std::string windowsName;
            GLFWwindow* window;

            bool framebufferResized = false;
    };

} // namespace kne
