#pragma once

#include <vector>

struct Vec2 {
    float x;
    float y;

    bool operator <(const Vec2& rhs) const
    {
        return x < rhs.x || y < rhs.y;
    }
};