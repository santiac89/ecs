#include "toolbar.h"
#include "imgui.h"
#include "map_editor.h"
#include "../utils/tileset_tool.h"
#include "../utils/entity_tool.h"

extern MapEditor gMapEditor; 

void Toolbar::Draw() {
    ImGui::Begin("Toolbar", nullptr);
    static bool tilesetToolActive = true;
    static bool entityToolActive = false;

    if (tilesetToolActive) {
        ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyle().Colors[ImGuiCol_ButtonActive]);
    } else {
        ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyle().Colors[ImGuiCol_Button]);
    }
    if (ImGui::Button("Tile", ImVec2(100, 0))) {
        tilesetToolActive = true;
        entityToolActive = false;
        gMapEditor.SetTool(new TileSetTool());
    }
    ImGui::PopStyleColor();

    ImGui::SameLine();

    if (entityToolActive) {
        ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyle().Colors[ImGuiCol_ButtonActive]);
    } else {
        ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyle().Colors[ImGuiCol_Button]);
    }
    if (ImGui::Button("Entity", ImVec2(100, 0))) {
        entityToolActive = true; 
        tilesetToolActive = false;
        gMapEditor.SetTool(new EntityTool());
    }
    ImGui::PopStyleColor();

    ImGui::End();
}