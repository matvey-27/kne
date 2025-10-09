#include "first_app.hpp"

#include <iostream>

namespace kne {
    void FirstApp::run(){
        std::cout << config.extensions.size()<< "\n";
        for (auto a : config.extensions)
            std::cout << a << "\n";
        while(!kneWindow.getClose()){
            // pass
        }
    }
}
