#pragma once

#include "../base/entity.h"
#include <vector>
#include <unordered_map>
#include <set>
#include <iostream>

class SpatialHashTable {

    std::vector<uint> mCellCount;
    std::unordered_map<uint, Entity> mParticleMap;
    std::vector<std::tuple<float,float,Entity>> mElements;

    float mSpacing;
    uint mTableSize;

    public:
    SpatialHashTable(float spacing, uint tableSize) {
        mSpacing = spacing;
        mTableSize = tableSize;
        mCellCount = std::vector<uint>(tableSize+1);
    }

    uint HashCoords(int x, int y) {
        return std::abs((x * 92837111) ^ (y * 689287499)) % mTableSize;
    }

    uint IntCoord(float coord) {
        return std::floor(coord / mSpacing);
    }

    void Reset() {
        mParticleMap.clear();
        // mCellCount.clear();
        mCellCount = std::vector<uint>(mTableSize+1, 0);
        mElements.clear();
    }

    void Insert(float x, float y, Entity entity) {
        uint h = HashCoords(IntCoord(x), IntCoord(y));
        mCellCount[h]++;
        mElements.push_back({ x, y, entity });
    }

    void CalculateParticleMap() {
        uint sum = 0;

        for (uint i = 0; i < mTableSize; i++) {
            sum += mCellCount[i];
            mCellCount[i] = sum; 
        }

        for (const auto e : mElements) {
            uint h = HashCoords(
                IntCoord(std::get<0>(e)), 
                IntCoord(std::get<1>(e))
            );

            mCellCount[h]--;
            mParticleMap[mCellCount[h]] = std::get<2>(e);
        }

    }

    std::set<Entity> GetNear(float sx, float sy, float maxDistance) {
        std::set<Entity> entities;

        int minX = IntCoord(sx - maxDistance);
        int maxX = IntCoord(sx + maxDistance);
        int minY = IntCoord(sy - maxDistance);
        int maxY = IntCoord(sy + maxDistance);

        for (float x = minX; x <= maxX; x++) {
            for (float y = minY; y <= maxY; y++) {
                uint h = HashCoords(x, y);
                uint start = mCellCount[h];
                uint end = mCellCount[h + 1];

                for (uint i = start; i < end; i++) {
                    entities.insert(mParticleMap[i]);
                }
            }
        }

        return entities;
    }

};