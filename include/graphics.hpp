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
