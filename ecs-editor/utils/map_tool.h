#pragma once

#include "../entities/map.h"

class MapTool {
    public:
        virtual void OnLeftClick(int x, int y, Map& tilemap) = 0;
        virtual void OnRightClick(int x, int y, Map& tilemap) = 0;
};