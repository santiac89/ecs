#pragma once

#include "../entities/texture.h"
#include "../entities/map.h"
#include "../entities/tileset.h"

class TileSetToolbar {
    private:
        Texture mTilesetTexture;
        TileSet mTileset;
        bool mIsSolid;
        int mSelectedTileId;
        int mHoveredTileId;
        float mZoom;
    public:
        void LoadTileSet(TileSet tileSet);
        Tile GetSelectedTile();
        void Draw();
};