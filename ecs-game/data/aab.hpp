#pragma once

#include "vec2.h"

// Axis-aligned bounding box with half dimension and center
struct AABB
{
    Vec2 center;
    float halfDimension;
 
    AABB(Vec2 _center, float _halfDimension) : center(_center), halfDimension(_halfDimension) {}

    bool ContainsPoint(Vec2 point) {
        return(
            point.x >= center.x - halfDimension && 
            point.x <= center.x + halfDimension && 
            point.y >= center.y - halfDimension && 
            point.y <= center.y + halfDimension
        );
    }

    bool Intersects(AABB other) {
        return (
            center.x - halfDimension <= other.center.x + other.halfDimension && 
            center.x + halfDimension >= other.center.x - other.halfDimension && 
            center.y - halfDimension <= other.center.y + other.halfDimension &&
            center.y + halfDimension >= other.center.y - other.halfDimension
        );
    }
};