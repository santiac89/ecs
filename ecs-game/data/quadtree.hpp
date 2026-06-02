#pragma once

#include <set>
#include "vec2.h"
#include "aab.hpp"
#include "../base/entity.h"


class QuadTree {
    public:
    int QT_NODE_CAPACITY = 4;
    float left;
    float top;
    float right;
    float bottom;
    std::unordered_map<float, std::unordered_map<float, Entity>> entities;

    std::shared_ptr<QuadTree> northWest;
    std::shared_ptr<QuadTree> northEast;
    std::shared_ptr<QuadTree> southWest;
    std::shared_ptr<QuadTree> southEast;

    QuadTree(float _left, float _top, float _right, float _bottom) : left(_left), top(_top), right(_right), bottom(_bottom) {}

    static std::shared_ptr<QuadTree> Create(float _left, float _top, float _right, float _bottom) {
        return std::make_shared<QuadTree>(_left, _top, _right, _bottom);
    }

    // float WorldToQuadtreeX(float x) {
    //     return x - left + (right - left) / 2;
    // }
    // float WorldToQuadtreeY(float y) {
    //     return y - top + (bottom - top) / 2;
    // }

    bool ContainsPoint(float x, float y) {
        return(
            x >= left && 
            x <= right && 
            y >= top && 
            y <= bottom
        );
    }

    bool Intersects(float left, float top, float right, float bottom) {
        return (
            this->left <= right && 
            this->right >= left && 
            this->top <= bottom && 
            this->bottom >= top
        );
    }
    
    bool Insert(float x, float y, Entity entity) {

        if (!ContainsPoint(x, y)) {
            return false;
        }

        // If there is space in this quad tree and if it doesn't have subdivisions, add the object here
        if (entities.size() < QT_NODE_CAPACITY && northWest == nullptr)
        {
            entities[x][y] = entity;
            return true;
        }

         // Otherwise, subdivide and then add the point to whichever node will accept it
         if (northWest == nullptr)
            Subdivide();
         // We have to add the points/data contained in this quad array to the new quads if we only want
         // the last node to hold the data
     
         if (northWest->Insert(x, y, entity)) return true;
         if (northEast->Insert(x, y, entity)) return true;
         if (southWest->Insert(x, y, entity)) return true;
         if (southEast->Insert(x, y, entity)) return true;
     
         // Otherwise, the point cannot be inserted for some unknown reason (this should never happen)
         return false;
    }

    void Subdivide() {
        float halfWidth = (right - left) / 2;
        float halfHeight = (bottom - top) / 2;
        northWest = std::make_shared<QuadTree>(left, top, left + halfWidth, top + halfHeight);
        northEast = std::make_shared<QuadTree>(left + halfWidth, top, right, top + halfHeight);
        southWest = std::make_shared<QuadTree>(left, top + halfHeight, left + halfWidth, bottom);
        southEast = std::make_shared<QuadTree>(left + halfWidth, top + halfHeight, right, bottom);
    } 
    
    std::vector<Entity> QueryRange(float left, float top, float right, float bottom) {
         // Prepare an array of results
        //  Array of XY entitiesInRange;
        std::vector<Entity> entitiesInRange;
     
        //  // Automatically abort if the range does not intersect this quad
         if (!Intersects(left, top, right, bottom))
            return entitiesInRange; // empty list
     
        //  // Check objects at this quad level
        for (const auto x : entities) {
            for (const auto y : x.second) {
                if (ContainsPoint(x.first, y.first)) {
                    entitiesInRange.push_back(y.second);
                }
            }
        }
     
         // Terminate here, if there are no children
        if (northWest == nullptr)
            return entitiesInRange;
     
        //  // Otherwise, add the points from the children
        auto northWestRange = northWest->QueryRange(left, top, right, bottom);
        entitiesInRange.insert(entitiesInRange.end(), northWestRange.begin(), northWestRange.end());
        auto northEastRange = northEast->QueryRange(left, top, right, bottom);
        entitiesInRange.insert(entitiesInRange.end(), northEastRange.begin(), northEastRange.end());
        auto southWestRange = southWest->QueryRange(left, top, right, bottom);
        entitiesInRange.insert(entitiesInRange.end(), southWestRange.begin(), southWestRange.end());
        auto southEastRange = southEast->QueryRange(left, top, right, bottom);
        entitiesInRange.insert(entitiesInRange.end(), southEastRange.begin(), southEastRange.end());
     
        return entitiesInRange;
    }


};