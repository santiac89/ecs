#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <SDL3/SDL.h>

struct AnimationComponent {
    std::string textureName;
    int frameCount;
    float fps;
    bool loop;
    bool playing;
    int currentFrame = 0;
    float lastFrameTime = 0;
};