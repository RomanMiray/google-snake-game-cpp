#pragma once

#include <cstdint>
#include <SDL3/SDL.h>

namespace Colors
{
    constexpr SDL_Color white = {255, 255, 255, 255};
    constexpr SDL_Color black = {0, 0, 0, 255};
    constexpr SDL_Color transparent_black = {0, 0, 0, 170};

    constexpr SDL_Color grid_light = {179, 214, 101, 255};
    constexpr SDL_Color grid_dark = {172, 208, 94, 255};

    constexpr SDL_Color upper_menu_green = {84, 116, 54, 255};
    constexpr SDL_Color grid_background = {98, 137, 64, 255};
};

