#pragma once

#include <SDL3/SDL.h>
#include <string>

struct SpriteComponent
{
    std::string textureName;
    float x = 0;
    float y = 0;
    float width = 16;
    float height = 16;
    bool flipX = false;
    bool flipY = false;
    int layer = 0;  
};