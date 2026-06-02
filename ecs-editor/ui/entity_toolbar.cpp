#include "entity_toolbar.h"
#include "../imgui-docking/imgui.h"
#include "../utils/image_loader.h"
#include "../utils/texture_manager.hpp"

extern TextureManager gTextureManager;

extern ImColor RED_COLOR;
extern ImColor FAINT_GRAY_COLOR;



Tile EntityToolbar::GetSelectedTile() {
    // return Tile{mSelectedTileId, mIsSolid};
}

void EntityToolbar::Draw() {
    ImGui::Begin("Entity", NULL, ImGuiWindowFlags_NoScrollbar);
    ImGui::Checkbox("Lookup Player", &mIsLookupPlayer);
    ImGui::Checkbox("Patrol", &mIsPatrol);
    if (ImGui::CollapsingHeader("Patrol Pattern", &mIsPatrol)) {
    }
    ImGui::End();
}
