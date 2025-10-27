#include <iostream>
#include <cstdlib>

#include "HelloTriangle.h"

int main() {
    auto *triangle = new HelloTriangle();

    try {
        triangle->run();
    }catch (std::exception &e) {
        std::fprintf(stderr, "Fatal: %s\n", e.what());
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}