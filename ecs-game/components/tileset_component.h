#pragma once

#include <SDL3/SDL.h>

struct TilesetComponent {
    int tileSize;
    SDL_Texture* texture;
};