#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "telemetry.hpp"

void drawDashboard(
    SDL_Renderer* renderer,
    TTF_Font* font,
    TTF_Font* smallFont,
    const SystemStats& stats
);
