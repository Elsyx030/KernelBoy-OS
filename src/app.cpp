#include "graphics.hpp"
#include "input.hpp"
#include "screen.hpp"
#include "dashboard.hpp"
#include "telemetry.hpp"
#include "cpu.hpp"
#include "controller.hpp"
#include "library.hpp"
#include <cstdlib>

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <iostream>

int main() {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) != 0) {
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

    Controller controller;
    controller.connect();

    bool running = true;
    bool dirty = true;
    int selected = 0;
    ScreenManager screens;
    GameLibrary library;
    bool libraryLoaded = false;

    const char* databasePath =
        std::getenv("KERNELBOY_DB");

    if (!databasePath)
        databasePath = "data/kernelboy.db";
    SystemStats stats;
    CpuMonitor cpu;
    Uint32 lastUpdate = 0;

    const char* labels[] = {
        "PLAY", "LIBRARY", "SETTINGS", "SYSTEM"
    };

    std::cout << "KernelBoy OS v0.0.5 started"
              << std::endl;

    while (running) {
        SDL_Event event;


        while (SDL_PollEvent(&event)) {
            Action action = controller.process(event);

            if (event.type == SDL_WINDOWEVENT) {
                dirty = true;
            }

            if (action == Action::NONE) continue;

            switch (action) {
                case Action::UP:
                    if (screens.getCurrent() == Screen::LIBRARY) {
                        library.up();
                        break;
                    }
                    if (screens.isMain())
                        selected = moveSelection(selected, Direction::UP);
                    break;

                case Action::DOWN:
                    if (screens.getCurrent() == Screen::LIBRARY) {
                        library.down();
                        break;
                    }
                    if (screens.isMain())
                        selected = moveSelection(selected, Direction::DOWN);
                    break;

                case Action::LEFT:
                    if (screens.isMain())
                        selected = moveSelection(selected, Direction::LEFT);
                    break;

                case Action::RIGHT:
                    if (screens.isMain())
                        selected = moveSelection(selected, Direction::RIGHT);
                    break;

                case Action::SELECT:
                    if (screens.getCurrent() == Screen::LIBRARY) {
                        const Game* game = library.current();

                        if (libraryLoaded && game) {
                            std::cout << "Selected game: "
                                      << game->title
                                      << " | " << game->filepath
                                      << std::endl;
                        }

                        break;
                    }
                    if (screens.isMain()) {
                        screens.select(selected);

                        if (screens.getCurrent() == Screen::LIBRARY) {
                            libraryLoaded = library.load(databasePath);

                            std::cout << "Library entries: "
                                      << library.entries().size()
                                      << std::endl;
                        }

                        std::cout << "Selected: "
                                  << labels[selected]
                                  << std::endl;

                        if (screens.getCurrent() == Screen::SYSTEM) {
                            cpu = CpuMonitor{};
                            stats = readSystemStats();
                            stats.cpuUsage = cpu.sample();
                            lastUpdate = SDL_GetTicks();
                        }
                    }
                    break;

                case Action::BACK:
                    if (!screens.isMain())
                        screens.back();
                    break;

                case Action::FULLSCREEN: {
                    Uint32 flags = SDL_GetWindowFlags(window);

                    bool fullscreen =
                        flags & SDL_WINDOW_FULLSCREEN;

                    if (SDL_SetWindowFullscreen(
                            window,
                            fullscreen ? 0 :
                            SDL_WINDOW_FULLSCREEN_DESKTOP
                        ) != 0) {
                        std::cerr << SDL_GetError() << std::endl;
                    }
                    break;
                }

                case Action::QUIT:
                    if (event.type == SDL_QUIT || screens.isMain())
                        running = false;
                    else
                        screens.back();
                    break;

                default:
                    break;
            }

            dirty = true;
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
                    if (libraryLoaded) {
                        drawLibrary(renderer, font, smallFont, library);
                    } else {
                        drawSubmenu(renderer, font, smallFont,
                                    "GAME LIBRARY", "Database error");
                    }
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

    controller.disconnect();

    TTF_CloseFont(font);
    TTF_CloseFont(smallFont);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    TTF_Quit();
    SDL_Quit();

    return 0;
}
