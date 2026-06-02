#include "new_map_modal.h"
#include "imgui.h"
#include "../entities/map.h"
#include "../entities/entity_config.h"

NewMapModal::NewMapModal() {
    mTilesHeight = 10;
    mTilesWidth = 10;
    mTileSetFile = "";
    mTileSize = 16;
    mFileBrowser = ImGui::FileBrowser();
    mFileBrowser.SetTitle("Load TileSet");
}

Map NewMapModal::GetMap() {
    Map map;
    map.tileset.filename = mTileSetFile;
    map.tileset.id = mTileSetFile;
    map.tileset.tileSize = mTileSize;
    map.width = mTilesWidth;
    map.height = mTilesHeight;
    map.tiles = std::vector<std::vector<Tile>>(mTilesWidth, std::vector<Tile>(mTilesHeight));
    map.entities = std::vector<std::vector<EntityConfig>>(mTilesWidth, std::vector<EntityConfig>(mTilesHeight));
    return map;
}

bool NewMapModal::Display() {
    ImGui::Text("TileSet");

    if (ImGui::Button("Load TileSet")) {
        mFileBrowser.Open();
    }

    ImGui::SameLine();
    ImGui::Text(mTileSetFile.c_str());

    ImGui::Text("Tile Size (In Pixels)");
    ImGui::InputInt("##TileSize", &mTileSize);

    mFileBrowser.Display();

    if(mFileBrowser.HasSelected()) {
        mTileSetFile = mFileBrowser.GetSelected().string();
        mFileBrowser.ClearSelected();
    }

    ImGui::Text("Map Size (In Tiles)");

    ImGui::Text("Width");
    ImGui::SameLine();
    ImGui::InputInt("##TilesWidth", &mTilesWidth);
    
    ImGui::Text("Height");
    ImGui::SameLine();
    ImGui::InputInt("##TilesHeight", &mTilesHeight);

    if (ImGui::Button("Create")) {
        ImGui::CloseCurrentPopup();
        return true;
    }
    ImGui::SameLine();
    if (ImGui::Button("Cancel")) {
        ImGui::CloseCurrentPopup();
    }
    
    return false;
}
