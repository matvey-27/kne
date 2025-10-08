#include "kne_window.hpp"
#include <GLFW/glfw3.h>

namespace kne {

    KneWindows::KneWindows(int w, int h, std::string name) : width(w), height(h), windowsName(name) {
        initWindow();
    }

    KneWindows::~KneWindows(){
        glfwDestroyWindow(window);
        glfwTerminate();
    }

    bool KneWindows::getClose(){
        return glfwWindowShouldClose(window);
    }

    void KneWindows::initWindow(){
        glfwInit();

        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
        glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

        window = glfwCreateWindow(width, height, windowsName.c_str(), nullptr, nullptr);
    }

}

