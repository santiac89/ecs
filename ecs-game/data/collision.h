#pragma once

#include "../base/entity.h"

struct Collision {
    Entity local;
    Entity remote;
    int directionX;
    int directionY;
    float depth;
};