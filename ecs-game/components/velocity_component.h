#pragma once

struct VelocityComponent
{
    float x;
    float y;

    bool IsZero() {
        return x == 0 && y == 0;
    }

};