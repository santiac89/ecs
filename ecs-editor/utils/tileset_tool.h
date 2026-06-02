#pragma once

#include "../entities/map.h"
#include "map_tool.h"
#include "../ui/tileset_toolbar.h"

extern TileSetToolbar gTileSetToolbar;

class TileSetTool : public MapTool {
    public:
        void OnLeftClick(int x, int y, Map& tilemap) override {
            tilemap.tiles[x][y] = gTileSetToolbar.GetSelectedTile();
        };

        void OnRightClick(int x, int y, Map& tilemap) override {
            tilemap.tiles[x][y] = Tile{.tileId = -1, .isSolid = false};
        };
};