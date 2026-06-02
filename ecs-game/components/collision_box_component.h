#pragma once

#include "../data/collision_tag.h"
#include "../base/entity.h"
#include "../data/collision.h"
#include "../base/coordinator.hpp"

struct CollisionBoxComponent {
    Entity entity;
    float x;
    float y;
    float width;
    float height;
    CollisionTag tag;
    bool isStatic = false;
    void (*onCollision)(Coordinator* coord, Collision collision) = nullptr;
};
