
#include "graphics.hpp"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <iostream>

constexpr int WIDTH = 320;
constexpr int HEIGHT = 240;

const SDL_Color DARK   = {15, 56, 15, 255};
const SDL_Color MEDIUM = {48, 98, 48, 255};
const SDL_Color LIGHT  = {139, 172, 15, 255};
const SDL_Color BRIGHT = {155, 188, 15, 255};

void setColor(SDL_Renderer* renderer, SDL_Color color) {
    SDL_SetRenderDrawColor(
        renderer, color.r, color.g, color.b, color.a
    );
}

void drawText(
    SDL_Renderer* renderer,
    TTF_Font* font,
    const char* text,
    int x,
    int y,
    SDL_Color color,
    bool centered = false
) {
    SDL_Surface* surface =
        TTF_RenderUTF8_Solid(font, text, color);

    if (!surface) {
        std::cerr << TTF_GetError() << '\n';
        return;
    }

    SDL_Texture* texture =
        SDL_CreateTextureFromSurface(renderer, surface);

    if (!texture) {
        std::cerr << SDL_GetError() << '\n';
        SDL_FreeSurface(surface);
        return;
    }

    SDL_Rect destination = {
        centered ? x - surface->w / 2 : x,
        centered ? y - surface->h / 2 : y,
        surface->w,
        surface->h
    };

    SDL_RenderCopy(
        renderer, texture, nullptr, &destination
    );

    SDL_DestroyTexture(texture);
    SDL_FreeSurface(surface);
}


void drawMenu(
    SDL_Renderer* renderer,
    TTF_Font* font,
    TTF_Font* smallFont,
    int selected
) {
        setColor(renderer, DARK);
        SDL_RenderClear(renderer);

        // Header
        drawText(renderer, font,
                 "KERNELBOY OS", 12, 8, BRIGHT);

        drawText(renderer, smallFont,
                 "v0.0.5", 266, 12, BRIGHT);

        setColor(renderer, LIGHT);
        SDL_RenderDrawLine(renderer, 12, 30, 308, 30);

        // Menu
        const char* labels[] = {
            "PLAY", "LIBRARY", "SETTINGS", "SYSTEM"
        };

        for (int i = 0; i < 4; i++) {
            SDL_Rect tile = {
                12 + (i % 2) * 152,
                42 + (i / 2) * 83,
                144,
                75
            };

            bool isSelected = (i == selected);

            setColor(renderer, isSelected ? DARK : BRIGHT);
            SDL_RenderFillRect(renderer, &tile);

            setColor(renderer, LIGHT);
            SDL_RenderDrawRect(renderer, &tile);

            drawText(
                renderer,
                font,
                labels[i],
                tile.x + tile.w / 2,
                tile.y + tile.h / 2,
                selected ? DARK : BRIGHT,
                true
            );
        }

        // Footer
        setColor(renderer, LIGHT);
        SDL_RenderDrawLine(renderer, 12, 211, 308, 211);

        drawText(renderer, smallFont,
                 "A: SELECT", 12, 220, BRIGHT);

        drawText(renderer, smallFont,
                 "B: BACK", 260, 220, BRIGHT);

}

bool renderMenu(const char* filename, int selected) {
    if (TTF_Init() == -1) {
        std::cerr << TTF_GetError() << '\n';
        return false;
    }

    const char* fontPath =
        "assets/fonts/DejaVuSansMono-Bold.ttf";

    TTF_Font* font = TTF_OpenFont(fontPath, 14);
    TTF_Font* smallFont = TTF_OpenFont(fontPath, 10);

    SDL_Surface* surface = SDL_CreateRGBSurfaceWithFormat(
        0, WIDTH, HEIGHT, 32, SDL_PIXELFORMAT_RGBA32
    );

    SDL_Renderer* renderer = surface
        ? SDL_CreateSoftwareRenderer(surface)
        : nullptr;

    bool success = false;

    if (font && smallFont && surface && renderer) {
        drawMenu(renderer, font, smallFont, selected);
        SDL_RenderPresent(renderer);

        success = SDL_SaveBMP(surface, filename) == 0;

        if (!success) {
            std::cerr << SDL_GetError() << '\n';
        }
    } else {
        std::cerr << "Graphics initialization failed\n";
        std::cerr << SDL_GetError() << '\n';
    }

    if (renderer) SDL_DestroyRenderer(renderer);
    if (surface) SDL_FreeSurface(surface);
    if (font) TTF_CloseFont(font);
    if (smallFont) TTF_CloseFont(smallFont);

    TTF_Quit();

    return success;
}

void drawSubmenu(
    SDL_Renderer* renderer,
    TTF_Font* font,
    TTF_Font* smallFont,
    const char* title,
    const char* message
) {
    setColor(renderer, DARK);
    SDL_RenderClear(renderer);

    drawText(renderer, font, title, 12, 8, BRIGHT);
    drawText(renderer, smallFont, "v0.0.5", 266, 12, BRIGHT);

    setColor(renderer, LIGHT);
    SDL_RenderDrawLine(renderer, 12, 30, 308, 30);

    SDL_Rect panel = {12, 42, 296, 156};

    setColor(renderer, MEDIUM);
    SDL_RenderFillRect(renderer, &panel);

    setColor(renderer, LIGHT);
    SDL_RenderDrawRect(renderer, &panel);

    drawText(renderer, font, message,
             160, 120, BRIGHT, true);

    SDL_RenderDrawLine(renderer, 12, 211, 308, 211);

    drawText(renderer, smallFont,
             "B: BACK", 12, 220, BRIGHT);
}

void drawLibrary(
    SDL_Renderer* renderer,
    TTF_Font* font,
    TTF_Font* smallFont,
    const GameLibrary& library
) {
    setColor(renderer, DARK);
    SDL_RenderClear(renderer);

    drawText(renderer, font,
             "GAME LIBRARY", 12, 8, BRIGHT);

    const auto& games = library.entries();
    const auto selected = library.selection();

    std::string counter =
        std::to_string(games.empty() ? 0 : selected + 1)
        + "/" + std::to_string(games.size());

    drawText(renderer, smallFont,
             counter.c_str(), 250, 12, BRIGHT);

    setColor(renderer, LIGHT);
    SDL_RenderDrawLine(renderer, 12, 30, 308, 30);

    if (games.empty()) {
        drawText(renderer, font,
                 "No ROMs found",
                 160, 115, BRIGHT, true);
    }

    constexpr std::size_t visible = 5;

    std::size_t start = selected >= visible
        ? selected - visible + 1
        : 0;

    for (std::size_t i = 0;
         i < visible && start + i < games.size();
         ++i) {

        std::size_t index = start + i;
        const auto& game = games[index];

        int y = 39 + static_cast<int>(i) * 33;

        bool active = index == selected;

        SDL_Rect row = {12, y, 296, 29};

        setColor(renderer, active ? BRIGHT : MEDIUM);
        SDL_RenderFillRect(renderer, &row);

        setColor(renderer, LIGHT);
        SDL_RenderDrawRect(renderer, &row);

        SDL_Color foreground = active ? DARK : BRIGHT;

        if (active) {
            drawText(renderer, font,
                     ">", 18, y + 6, foreground);
        }

        SDL_Rect clip = {34, y, 218, 29};
        SDL_RenderSetClipRect(renderer, &clip);

        drawText(renderer, font,
                 game.title.c_str(),
                 34, y + 6, foreground);

        SDL_RenderSetClipRect(renderer, nullptr);

        std::string platform = "?";

        if (game.platform == "Game Boy")
            platform = "GB";
        else if (game.platform == "Game Boy Color")
            platform = "GBC";
        else if (game.platform == "Game Boy Advance")
            platform = "GBA";
        else if (game.platform == "Nintendo Entertainment System")
            platform = "NES";
        else if (game.platform == "Super Nintendo" ||
                 game.platform == "Super Nintendo SFC")
            platform = "SNES";

        drawText(renderer, smallFont,
                 platform.c_str(),
                 271, y + 9, foreground);
    }

    setColor(renderer, LIGHT);
    SDL_RenderDrawLine(renderer, 12, 211, 308, 211);

    drawText(renderer, smallFont,
             "A: SELECT", 12, 220, BRIGHT);

    drawText(renderer, smallFont,
             "B: BACK", 260, 220, BRIGHT);
}
