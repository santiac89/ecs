#pragma once

#include "../entities/entity_config.h"
#include "map_tool.h"
#include "../ui/tileset_toolbar.h"

extern TileSetToolbar gTileSetToolbar;

class EntityTool : public MapTool {

    EntityType mEntityType = ENTITY_TYPE_PLAYER;
    int mLastPlayerX = 0;
    int mLastPlayerY = 0;
    
    public:
        void OnLeftClick(int x, int y, Map& tilemap) override {
            if (mEntityType == ENTITY_TYPE_PLAYER) {
                tilemap.entities[mLastPlayerX][mLastPlayerY] = EntityConfig{.type = ENTITY_TYPE_NONE};
                mLastPlayerX = x;
                mLastPlayerY = y;
            } 
            
            tilemap.entities[x][y] = EntityConfig{.type = mEntityType};
        };

        void OnRightClick(int x, int y, Map& tilemap) override {
            tilemap.entities[x][y] = EntityConfig{.type = ENTITY_TYPE_NONE};
        };
};