#include "graphics.hpp"
#include <iostream>

int main() {
    if (!renderMenu("build/menu.bmp")) {
        return 1;
    }

    std::cout << "KernelBoy: Rendering successful!\n";
    return 0;
}
