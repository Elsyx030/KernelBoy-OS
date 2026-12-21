#include "controller.hpp"
#include <iostream>

Controller::~Controller() {
    disconnect();
}

void Controller::connect() {
    if (device) return;

    for (int i = 0; i < SDL_NumJoysticks(); ++i) {
        if (!SDL_IsGameController(i)) continue;

        device = SDL_GameControllerOpen(i);

        if (device) {
            const char* name = SDL_GameControllerName(device);

            std::cout << "Controller connected: "
                      << (name ? name : "Unknown")
                      << std::endl;
            return;
        }

        std::cerr << SDL_GetError() << '\n';
    }
}

void Controller::disconnect() {
    if (device) {
        SDL_GameControllerClose(device);
        device = nullptr;

        std::cout << "Controller disconnected"
                  << std::endl;
    }
}

Action Controller::process(const SDL_Event& event) {
    switch (event.type) {
        case SDL_QUIT:
            return Action::QUIT;

        case SDL_CONTROLLERDEVICEADDED:
            connect();
            break;

        case SDL_CONTROLLERDEVICEREMOVED:
            if (device) {
                auto* joystick =
                    SDL_GameControllerGetJoystick(device);

                if (joystick &&
                    SDL_JoystickInstanceID(joystick)
                    == event.cdevice.which) {
                    disconnect();
                    connect();
                }
            }
            break;

        case SDL_KEYDOWN:
            if (event.key.repeat) return Action::NONE;

            switch (event.key.keysym.sym) {
                case SDLK_UP: return Action::UP;
                case SDLK_DOWN: return Action::DOWN;
                case SDLK_LEFT: return Action::LEFT;
                case SDLK_RIGHT: return Action::RIGHT;
                case SDLK_RETURN: return Action::SELECT;
                case SDLK_BACKSPACE: return Action::BACK;
                case SDLK_ESCAPE: return Action::QUIT;
                case SDLK_F11: return Action::FULLSCREEN;
            }
            break;

        case SDL_CONTROLLERBUTTONDOWN:
            if (!device) return Action::NONE;

            if (SDL_JoystickInstanceID(
                    SDL_GameControllerGetJoystick(device))
                != event.cbutton.which) {
                return Action::NONE;
            }

            switch (event.cbutton.button) {
                case SDL_CONTROLLER_BUTTON_DPAD_UP:
                    return Action::UP;

                case SDL_CONTROLLER_BUTTON_DPAD_DOWN:
                    return Action::DOWN;

                case SDL_CONTROLLER_BUTTON_DPAD_LEFT:
                    return Action::LEFT;

                case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:
                    return Action::RIGHT;

                case SDL_CONTROLLER_BUTTON_A:
                    return Action::SELECT;

                case SDL_CONTROLLER_BUTTON_B:
                    return Action::BACK;

                case SDL_CONTROLLER_BUTTON_START:
                    return Action::FULLSCREEN;
            }
            break;
    }

    return Action::NONE;
}
