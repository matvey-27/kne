#include "first_app.hpp"

#include <cstdlib>
#include <exception>
#include <iostream>
#include <stdexcept>

int main(){
    kne::FirstApp app{};

    try {
        app.run();
    } catch (const std::exception &e) {
        std::cerr << e.what() << "\n";
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
