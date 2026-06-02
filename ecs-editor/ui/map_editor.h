#pragma once

#include "../entities/map.h"
#include "../entities/texture.h"
#include "../utils/map_tool.h"
#include "../utils/tileset_tool.h"

class MapEditor {
    private:
        Texture mTilesetTexture;
        Map mMap;
        Tile mSelectedTile;
        ImVec2 mCenter;
        float mZoom;
        bool mDragging;
        ImVec2 mDragOrigin;
        bool mShowIsSolid;
        bool mShowGrid;
        bool mShowEntities;
        MapTool* mTool = new TileSetTool();
    public:
        Map GetMap();
        void SetSelectedTile(Tile tile);
        void LoadMap(Map map);
        void Draw();
        void SetTool(MapTool* tool);
    
};