#pragma once

#include "kne_window.hpp"

namespace kne {

class FirstApp {
    public:
    static constexpr int WIDTH = 800;
    static constexpr int HEIGHT = 600;
    void run();

    private:
    KneWindows kneWindow{WIDTH, HEIGHT, "first_app"};
};
}  
