#include "graphics.hpp"
#include "input.hpp"
#include "screen.hpp"
#include "dashboard.hpp"
#include "telemetry.hpp"
#include "cpu.hpp"

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <iostream>

int main() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << SDL_GetError() << '\n';
        return 1;
    }

    if (TTF_Init() != 0) {
        std::cerr << TTF_GetError() << '\n';
        SDL_Quit();
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "KernelBoy OS",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        640, 480,
        SDL_WINDOW_SHOWN
    );

    SDL_Renderer* renderer = window
        ? SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE)
        : nullptr;

    const char* fontPath =
        "assets/fonts/DejaVuSansMono-Bold.ttf";

    TTF_Font* font = TTF_OpenFont(fontPath, 14);
    TTF_Font* smallFont = TTF_OpenFont(fontPath, 10);

    if (!window || !renderer || !font || !smallFont) {
        std::cerr << "Initialization failed: "
                  << SDL_GetError() << '\n';

        if (font) TTF_CloseFont(font);
        if (smallFont) TTF_CloseFont(smallFont);
        if (renderer) SDL_DestroyRenderer(renderer);
        if (window) SDL_DestroyWindow(window);

        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_RenderSetLogicalSize(renderer, 320, 240);

    bool running = true;
    bool dirty = true;
    int selected = 0;
    ScreenManager screens;
    SystemStats stats;
    CpuMonitor cpu;
    Uint32 lastUpdate = 0;

    const char* labels[] = {
        "PLAY", "LIBRARY", "SETTINGS", "SYSTEM"
    };

    std::cout << "KernelBoy OS v0.0.4 started"
              << std::endl;

    while (running) {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }

            if (event.type == SDL_KEYDOWN) {
                switch (event.key.keysym.sym) {
                    case SDLK_UP:
                        if (screens.isMain()) {
selected = moveSelection(
                            selected, Direction::UP);
                        }
                        break;

                    case SDLK_DOWN:
                        if (screens.isMain()) {
selected = moveSelection(
                            selected, Direction::DOWN);
                        }
                        break;

                    case SDLK_LEFT:
                        if (screens.isMain()) {
selected = moveSelection(
                            selected, Direction::LEFT);
                        }
                        break;

                    case SDLK_RIGHT:
                        if (screens.isMain()) {
selected = moveSelection(
                            selected, Direction::RIGHT);
                        }
                        break;

                    case SDLK_RETURN:
                        if (screens.isMain()) {
                            screens.select(selected);
                            stats = readSystemStats();
            stats.cpuUsage = cpu.sample();
                            lastUpdate = SDL_GetTicks();
                        }
                        std::cout << "Selected: "
                                  << labels[selected]
                                  << std::endl;
                        break;

                    case SDLK_ESCAPE:
                    case SDLK_BACKSPACE:
                        if (!screens.isMain()) {
                            screens.back();
                        } else {
                            running = false;
                        }
                        break;
                }

                dirty = true;
            }

            if (event.type == SDL_WINDOWEVENT) {
                dirty = true;
            }
        }

        if (screens.getCurrent() == Screen::SYSTEM &&
            SDL_GetTicks() - lastUpdate >= 1000) {
            stats = readSystemStats();
            stats.cpuUsage = cpu.sample();
            lastUpdate = SDL_GetTicks();
            dirty = true;
        }

        if (dirty && running) {
            switch (screens.getCurrent()) {
                case Screen::MAIN:
                    drawMenu(renderer, font, smallFont, selected);
                    break;

                case Screen::SYSTEM:
                    drawDashboard(renderer, font, smallFont, stats);
                    break;

                case Screen::PLAY:
                    drawSubmenu(renderer, font, smallFont,
                                "PLAY", "No game running");
                    break;

                case Screen::LIBRARY:
                    drawSubmenu(renderer, font, smallFont,
                                "GAME LIBRARY", "No ROMs found");
                    break;

                case Screen::SETTINGS:
                    drawSubmenu(renderer, font, smallFont,
                                "SETTINGS", "Coming soon");
                    break;
            }
            SDL_RenderPresent(renderer);
            dirty = false;
        }

        SDL_Delay(16);
    }

    TTF_CloseFont(font);
    TTF_CloseFont(smallFont);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    TTF_Quit();
    SDL_Quit();

    return 0;
}
