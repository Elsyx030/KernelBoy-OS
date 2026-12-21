#pragma once

#include <SDL2/SDL.h>

enum class Action {
    NONE,
    UP,
    DOWN,
    LEFT,
    RIGHT,
    SELECT,
    BACK,
    FULLSCREEN,
    QUIT
};

class Controller {
private:
    SDL_GameController* device = nullptr;

public:
    Controller() = default;
    ~Controller();

    Controller(const Controller&) = delete;
    Controller& operator=(const Controller&) = delete;

    void connect();
    void disconnect();

    Action process(const SDL_Event& event);
};
