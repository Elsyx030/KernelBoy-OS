#include "controller.hpp"
#include <iostream>

int main() {
    Controller controller;

    struct Test {
        SDL_Keycode key;
        Action expected;
    };

    Test tests[] = {
        {SDLK_UP, Action::UP},
        {SDLK_DOWN, Action::DOWN},
        {SDLK_LEFT, Action::LEFT},
        {SDLK_RIGHT, Action::RIGHT},
        {SDLK_RETURN, Action::SELECT},
        {SDLK_BACKSPACE, Action::BACK},
        {SDLK_F11, Action::FULLSCREEN},
        {SDLK_ESCAPE, Action::QUIT},
        {SDLK_x, Action::NONE}
    };

    for (const auto& test : tests) {
        SDL_Event event{};
        event.type = SDL_KEYDOWN;
        event.key.keysym.sym = test.key;

        if (controller.process(event) != test.expected) {
            std::cerr << "Input mapping failed\n";
            return 1;
        }
    }

    SDL_Event repeat{};
    repeat.type = SDL_KEYDOWN;
    repeat.key.keysym.sym = SDLK_RETURN;
    repeat.key.repeat = 1;

    if (controller.process(repeat) != Action::NONE)
        return 1;

    std::cout << "Controller mapping tests passed!\n";

    return 0;
}
