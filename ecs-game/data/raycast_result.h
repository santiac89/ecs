#pragma once 

#include "../base/entity.h"

struct RayCastResult {
    Entity from;
    Entity hit;
    float distance;
};