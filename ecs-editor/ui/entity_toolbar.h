#pragma once

#include "../entities/texture.h"
#include "../entities/map.h"
#include "../entities/tileset.h"

class EntityToolbar {
    private:
        bool mIsLookupPlayer;
        bool mIsPatrol;
    public:
        Tile GetSelectedTile();
        void Draw();
};