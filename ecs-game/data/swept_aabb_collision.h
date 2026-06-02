#pragma once

#include "../base/entity.h"

struct SweptAABBCollision {
    Entity local;
    Entity remote;
    float collisionTime;
    int normalX;
    int normalY;
};