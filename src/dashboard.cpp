#include <algorithm>
#include "dashboard.hpp"

#include <string>
#include <sstream>
#include <iomanip>

namespace {

const SDL_Color DARK   = {15, 56, 15, 255};
const SDL_Color MEDIUM = {48, 98, 48, 255};
const SDL_Color LIGHT  = {139, 172, 15, 255};
const SDL_Color BRIGHT = {155, 188, 15, 255};

void color(SDL_Renderer* r, SDL_Color c) {
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
}

void text(SDL_Renderer* r, TTF_Font* font,
          const std::string& value, int x, int y) {

    SDL_Surface* surface =
        TTF_RenderUTF8_Solid(font, value.c_str(), BRIGHT);

    if (!surface) return;

    SDL_Texture* texture =
        SDL_CreateTextureFromSurface(r, surface);

    if (texture) {
        SDL_Rect rect = {
            x, y, surface->w, surface->h
        };

        SDL_RenderCopy(r, texture, nullptr, &rect);
        SDL_DestroyTexture(texture);
    }

    SDL_FreeSurface(surface);
}

std::string decimal(double value) {
    std::ostringstream stream;
    stream << std::fixed << std::setprecision(1)
           << value;
    return stream.str();
}


void progressBar(
    SDL_Renderer* r,
    TTF_Font* font,
    int y,
    const std::string& label,
    const std::string& value,
    double percent
) {
    text(r, font, label, 12, y);
    text(r, font, value, 180, y);

    SDL_Rect background = {12, y + 15, 296, 12};

    color(r, MEDIUM);
    SDL_RenderFillRect(r, &background);

    if (percent >= 0) {
        percent = std::clamp(percent, 0.0, 100.0);

        SDL_Rect fill = {
            13, y + 16,
            static_cast<int>(294 * percent / 100.0),
            10
        };

        color(r, BRIGHT);
        SDL_RenderFillRect(r, &fill);
    }

    color(r, LIGHT);
    SDL_RenderDrawRect(r, &background);
}

void tile(SDL_Renderer* r,
          TTF_Font* font,
          TTF_Font* smallFont,
          int x, int y,
          const std::string& label,
          const std::string& value) {

    SDL_Rect rect = {x, y, 144, 56};

    color(r, MEDIUM);
    SDL_RenderFillRect(r, &rect);

    color(r, LIGHT);
    SDL_RenderDrawRect(r, &rect);

    text(r, smallFont, label, x + 8, y + 7);
    text(r, font, value, x + 8, y + 27);
}

}

void drawDashboard(
    SDL_Renderer* renderer,
    TTF_Font* font,
    TTF_Font* smallFont,
    const SystemStats& stats
) {
    color(renderer, DARK);
    SDL_RenderClear(renderer);

    text(renderer, font, "SYSTEM MONITOR", 12, 8);
    text(renderer, smallFont, "v0.0.5", 266, 12);

    color(renderer, LIGHT);
    SDL_RenderDrawLine(renderer, 12, 30, 308, 30);


    double memoryPercent = stats.memoryTotalMB > 0
        ? 100.0 * stats.memoryUsedMB / stats.memoryTotalMB
        : -1.0;

    double storagePercent = stats.storageTotalGB > 0
        ? 100.0 * (stats.storageTotalGB - stats.storageFreeGB)
          / stats.storageTotalGB
        : -1.0;

    progressBar(renderer, smallFont, 38,
        "CPU LOAD",
        stats.cpuUsage >= 0
            ? decimal(stats.cpuUsage) + "%"
            : "Sampling...",
        stats.cpuUsage);

    progressBar(renderer, smallFont, 73,
        "MEMORY",
        std::to_string(stats.memoryUsedMB) + " / " +
        std::to_string(stats.memoryTotalMB) + " MiB",
        memoryPercent);

    progressBar(renderer, smallFont, 108,
        "DISK UNAVAILABLE",
        decimal(stats.storageTotalGB - stats.storageFreeGB)
            + " / " + decimal(stats.storageTotalGB) + " GiB",
        storagePercent);

    tile(renderer, font, smallFont, 12, 143,
        "TEMPERATURE",
        stats.temperature >= 0
            ? decimal(stats.temperature) + " C"
            : "N/A");

    tile(renderer, font, smallFont, 164, 143,
        "UPTIME",
        decimal(stats.uptimeMinutes) + " min");

    color(renderer, LIGHT);
    SDL_RenderDrawLine(renderer, 12, 211, 308, 211);

    text(renderer, smallFont, "B: BACK", 12, 220);
    text(renderer, smallFont, "LIVE MONITOR", 232, 220);
}
