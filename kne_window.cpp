#include "kne_window.hpp"

#include <GLFW/glfw3.h>
#include <stdexcept>

namespace kne {
    KneWindow::KneWindow(int w, int h, std::string name) : width(w), height(h), windowsName(name) {
        initWindow();
    }

    KneWindow::~KneWindow(){
        glfwDestroyWindow(window);
        glfwTerminate();
    }

    bool KneWindow::getClose(){
        return glfwWindowShouldClose(window);
    }

    void KneWindow::createWindowSurface(VkInstance instance, VkSurfaceKHR *surface) {
        if (glfwCreateWindowSurface(instance, window, nullptr, surface) != VK_SUCCESS) {
            throw std::runtime_error("failed to create window surface!");
        }
    }


    void KneWindow::initWindow(){
        glfwInit();

        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
        glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

        window = glfwCreateWindow(width, height, windowsName.c_str(), nullptr, nullptr);
    }
}
