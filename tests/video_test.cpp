#include <SDL2/SDL.h>
#include <iostream>

int main() {
    std::cout << "KernelBoy Graphics Diagnostics\n\n";

    int count = SDL_GetNumVideoDrivers();

    for (int i = 0; i < count; i++) {
        std::cout << "[" << i << "] "
                  << SDL_GetVideoDriver(i)
                  << '\n';
    }

    return 0;
}
