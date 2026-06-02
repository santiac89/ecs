#include "map_editor.h"
#include "../imgui-docking/imgui.h"
#include "../utils/texture_manager.hpp"
#include "../ui/tileset_toolbar.h"
#include "alpaca/alpaca.h"

#include <iostream>
#include <fstream>

#include "../utils/image_loader.h"

extern TextureManager gTextureManager;
extern TileSetToolbar gTileSetToolbar;

extern ImColor RED_COLOR;
extern ImColor GREEN_COLOR;
extern ImColor FAINT_GRAY_COLOR;

std::unordered_map<EntityType, std::string> EntityIcons = {
    {ENTITY_TYPE_NONE, ""},
    {ENTITY_TYPE_PLAYER, "P"},
    {ENTITY_TYPE_ENEMY, "E"},
    {ENTITY_TYPE_ITEM, "I"},
};

void MapEditor::SetTool(MapTool* tool) {
    this->mTool = tool;
}

void MapEditor::LoadMap(Map map) {
    this->mZoom = 1;
    this->mCenter = ImVec2(0, 0);
    this->mDragging = false;
    this->mDragOrigin = ImVec2(0, 0);
    

    this->mMap = map;

    if (gTextureManager.HasTexture(map.tileset.id)) {
        this->mTilesetTexture = gTextureManager.GetTexture(map.tileset.id);
    } else {
        Texture texture = LoadTextureFromFile(map.tileset.filename.c_str());
        gTextureManager.SetTexture(map.tileset.id, texture);
        this->mTilesetTexture = texture;
    }

    gTileSetToolbar.LoadTileSet(map.tileset);

    this->mShowIsSolid = true;
    this->mShowGrid = true;
    this->mShowEntities = true;
}

Map MapEditor::GetMap() {
    return mMap;
}

void MapEditor::Draw() {
    ImGui::Begin("Map Editor", nullptr, ImGuiWindowFlags_MenuBar);
    if (ImGui::BeginMenuBar())
    {
            if (ImGui::BeginMenu("View"))
            {
                ImGui::MenuItem("Show IsSolid", NULL, &mShowIsSolid);
                ImGui::MenuItem("Show Grid", NULL, &mShowGrid);
                ImGui::MenuItem("Show Entities", NULL, &mShowEntities);
                ImGui::EndMenu();
            }
        ImGui::EndMenuBar();
    }
    ImVec2 windowPos = ImGui::GetCursorScreenPos();
    
    if (ImGui::IsWindowHovered())
    {
        ImVec2 mousePositionAbsolute = ImGui::GetMousePos();
        ImVec2 mousePositionRelative = ImVec2(mousePositionAbsolute.x - windowPos.x, mousePositionAbsolute.y - windowPos.y);

        mZoom += ImGui::GetIO().MouseWheel;

        if (mZoom < 1) {
            mZoom = 1;
        }

        if (ImGui::IsKeyDown(ImGuiKey_LeftShift)) {
            if (ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
                if (!mDragging) {
                    mDragging = true;
                    mDragOrigin = mCenter;
                }

                if (mDragging) {
                    ImVec2 newDelta = ImGui::GetMouseDragDelta(ImGuiMouseButton_Left);
                    mCenter.x = mDragOrigin.x + newDelta.x;
                    mCenter.y = mDragOrigin.y + newDelta.y;
                }
            }
    
        } else {
            if (mousePositionRelative.x >= 0 && mousePositionRelative.y >= 0) {
                int x = (mousePositionRelative.x - mCenter.x) / mZoom / mMap.tileset.tileSize;
                int y = (mousePositionRelative.y - mCenter.y) / mZoom / mMap.tileset.tileSize;
    
                if (x < mMap.width && y < mMap.height) {
                    if (ImGui::IsMouseDown(ImGuiMouseButton_Left)) {
                        mTool->OnLeftClick(x, y, mMap);
                    } else if (ImGui::IsMouseDown(ImGuiMouseButton_Right)) {
                        mTool->OnRightClick(x, y, mMap);
                    }
                }
            }
        }
        
        if (ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
            mDragging = false;
        }          
    }
    
    ImDrawList *list = ImGui::GetWindowDrawList();
    
    for (int x = 0; x < mMap.tiles.size(); x++) {
        for (int y = 0; y < mMap.tiles[x].size(); y++) {
            
            // Calculate where to draw
            float x1 = windowPos.x + mCenter.x + (x * mMap.tileset.tileSize * mZoom);
            float y1 = windowPos.y + mCenter.y + (y * mMap.tileset.tileSize * mZoom);
            float x2 = x1 + (mMap.tileset.tileSize * mZoom);
            float y2 = y1 + (mMap.tileset.tileSize * mZoom);

            if (mShowGrid) {
                list->AddRect(
                    ImVec2{ x1, y1 },
                    ImVec2{ x2, y2 },
                    FAINT_GRAY_COLOR
                );
            }

            if (mMap.tiles[x][y].tileId > -1) {
                float texture_x1 = 0;
                float texture_y1 = mMap.tiles[x][y].tileId * mMap.tileset.tileSize;
                float texture_x2 = mMap.tileset.tileSize;
                float texture_y2 = texture_y1 + mMap.tileset.tileSize;
                ImVec2 uv0 = ImVec2(texture_x1/mTilesetTexture.size.x, texture_y1/mTilesetTexture.size.y);
                ImVec2 uv1 = ImVec2(texture_x2/mTilesetTexture.size.x, texture_y2/mTilesetTexture.size.y);
                
                list->AddImage(
                    mTilesetTexture.texture, 
                    ImVec2{ x1, y1 },
                    ImVec2{ x2, y2 },
                    uv0,
                    uv1
                );
            }
            
            if (mShowIsSolid && mMap.tiles[x][y].isSolid) {
                list->AddRect(
                    ImVec2{ x1, y1 },
                    ImVec2{ x2, y2 },
                    RED_COLOR
                );
            }

            if (mShowEntities && mMap.entities[x][y].type != ENTITY_TYPE_NONE) {
                list->AddText(
                    ImVec2{ x1 + 5, y1 + 5},
                    GREEN_COLOR,
                    EntityIcons[mMap.entities[x][y].type].c_str()
                );
                list->AddRect(
                    ImVec2{ x1, y1 },
                    ImVec2{ x2, y2 },
                    GREEN_COLOR
                );
            }
        }
    }

    ImGui::End();
}