#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

bool renderMenu(const char* filename, int selected = 0);

void drawMenu(
    SDL_Renderer* renderer,
    TTF_Font* font,
    TTF_Font* smallFont,
    int selected
);

void drawSubmenu(
    SDL_Renderer* renderer,
    TTF_Font* font,
    TTF_Font* smallFont,
    const char* title,
    const char* message
);

#include "library.hpp"

void drawLibrary(
    SDL_Renderer* renderer,
    TTF_Font* font,
    TTF_Font* smallFont,
    const GameLibrary& library
);
