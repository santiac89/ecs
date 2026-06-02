#include "tileset_toolbar.h"
#include "../imgui-docking/imgui.h"
#include "../utils/image_loader.h"
#include "../utils/texture_manager.hpp"

extern TextureManager gTextureManager;

extern ImColor RED_COLOR;
extern ImColor FAINT_GRAY_COLOR;

void TileSetToolbar::LoadTileSet(TileSet tileSet) {
    mZoom = 1;
    mSelectedTileId = 0;
    mHoveredTileId = 0;
    mIsSolid = false;

    mTileset = tileSet;

    if (gTextureManager.HasTexture(tileSet.id)) {
        mTilesetTexture = gTextureManager.GetTexture(tileSet.id);
    } else {
        mTilesetTexture = LoadTextureFromFile(tileSet.filename.c_str());
        gTextureManager.SetTexture(tileSet.id, mTilesetTexture);
    }

    mZoom = 1;
}

Tile TileSetToolbar::GetSelectedTile() {
    return Tile{mSelectedTileId, mIsSolid};
}

void TileSetToolbar::Draw() {
    ImGui::Begin("TileSet", NULL, ImGuiWindowFlags_NoScrollbar);
    ImGui::Checkbox("Solid", &mIsSolid);

    ImGui::BeginChild("Tiles", ImVec2{0,0});
    float windowHeight = ImGui::GetWindowContentRegionMax().y;
    
    ImVec2 tilesetWindowPos = ImGui::GetCursorScreenPos();
    ImDrawList *list = ImGui::GetWindowDrawList();

    int tilesCount = mTilesetTexture.size.y / mTileset.tileSize;
    int tilesPerColumn = (windowHeight / (mTileset.tileSize * mZoom));
    int x = 0;
    int y = 0;

    for (int i = 0; i < tilesCount; i++) {

        if (y == tilesPerColumn) {
            x++;
            y = 0;
        }

        float texture_x1 = 0;
        float texture_y1 = i * mTileset.tileSize;
        float texture_x2 = mTileset.tileSize;
        float texture_y2 = texture_y1 + mTileset.tileSize;
        ImVec2 uv0 = ImVec2(texture_x1/mTilesetTexture.size.x, texture_y1/mTilesetTexture.size.y);
        ImVec2 uv1 = ImVec2(texture_x2/mTilesetTexture.size.x, texture_y2/mTilesetTexture.size.y);

        ImVec2 tilePosition = ImVec2{ tilesetWindowPos.x + (x * mTileset.tileSize * mZoom), tilesetWindowPos.y + (y * mTileset.tileSize * mZoom) };
        
        ImGui::SetCursorScreenPos(tilePosition);
        ImGui::Image(
            mTilesetTexture.texture, 
            ImVec2(mTileset.tileSize * mZoom, mTileset.tileSize * mZoom),
            uv0,
            uv1
        );

        if (mSelectedTileId == i) {
            list->AddRect(
                tilePosition,
                ImVec2(tilePosition.x + (mTileset.tileSize * mZoom), tilePosition.y + (mTileset.tileSize * mZoom) ),
                RED_COLOR
            );
        } else if (mHoveredTileId == i) {
            list->AddRect(
                tilePosition,
                ImVec2(tilePosition.x + (mTileset.tileSize * mZoom), tilePosition.y + (mTileset.tileSize * mZoom) ),
                FAINT_GRAY_COLOR
            );
        }

        y++;
    }


    if (ImGui::IsWindowHovered())
    {
        ImVec2 mousePositionAbsolute = ImGui::GetMousePos();
        ImVec2 mousePositionRelative = ImVec2(mousePositionAbsolute.x - tilesetWindowPos.x, mousePositionAbsolute.y - tilesetWindowPos.y);

        mZoom += ImGui::GetIO().MouseWheel;

        if (mZoom < 1) {
            mZoom = 1;
        }

        if (ImGui::IsMouseClicked(ImGuiMouseButton_Left) && mousePositionRelative.x >=0 && mousePositionRelative.y >=0 ) {
            int clickedTileX = (int) mousePositionRelative.x / mTileset.tileSize / mZoom;
            int clickedTileY = (int) mousePositionRelative.y / mTileset.tileSize / mZoom;
            mSelectedTileId = (clickedTileX * tilesPerColumn) + clickedTileY;
        }

        if (ImGui::IsWindowHovered()  && mousePositionRelative.x >=0 && mousePositionRelative.y >=0) {
            int hoveredTileX = (int) mousePositionRelative.x / mTileset.tileSize / mZoom;
            int hoveredTileY = (int) mousePositionRelative.y / mTileset.tileSize / mZoom;
            mHoveredTileId = (hoveredTileX * tilesPerColumn) + hoveredTileY;
        }
    }

    ImGui::EndChild();
    ImGui::End();
}
