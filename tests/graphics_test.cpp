#include "graphics.hpp"
#include <iostream>

int main() {
    for (int i = 0; i < 4; i++) {
        std::string filename =
            "build/menu_" + std::to_string(i) + ".bmp";

        if (!renderMenu(filename.c_str(), i)) {
            return 1;
        }
    }

    std::cout << "All menu states rendered!\n";
    return 0;
}
