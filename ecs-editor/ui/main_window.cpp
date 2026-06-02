#include "main_window.h"
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_opengl3.h"
#include "imgui_internal.h"
#include "map_editor.h"
#include "toolbar.h"
#include <fstream>
#include <iostream>
#include <vector>
#include <cstdint>
#include <alpaca/alpaca.h>

extern MapEditor gMapEditor;
extern TileSetToolbar gTileSetToolbar;
extern Toolbar gToolbar;

MainWindow::MainWindow() {
    mShowNewMapModal = false;
    mLoadMapDialog = ImGui::FileBrowser();
    mSaveMapDialog = ImGui::FileBrowser(ImGuiFileBrowserFlags_EnterNewFilename);
    mNewMapModal = NewMapModal();
    mLoadMapDialog.SetTitle("Load Map");
    mLoadMapDialog.SetTypeFilters({ ".bin" });
    mSaveMapDialog.SetTitle("Save Map");
}

void MainWindow::Display() {

    ImGui::SetNextWindowSize(ImVec2{ImGui::GetIO().DisplaySize.x, ImGui::GetIO().DisplaySize.y});
    ImGui::SetNextWindowPos(ImVec2{0,0});

    if (ImGui::BeginMainMenuBar())
    {
        if (ImGui::BeginMenu("File"))
        {
            if (ImGui::MenuItem("New")) {
                mShowNewMapModal = true;
            }

            if (ImGui::MenuItem("Save")) {
                mSaveMapDialog.Open();
            }

            if (ImGui::MenuItem("Load")) {
                mLoadMapDialog.Open();
            }

            ImGui::EndMenu();
        }

        ImGui::EndMainMenuBar();
    }


    if (mShowNewMapModal) {
        ImGui::OpenPopup("New Tilemap");
    }

    if (ImGui::BeginPopupModal("New Tilemap", NULL, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_AlwaysAutoResize)) {
        mShowNewMapModal = false;

        if (mNewMapModal.Display()) {
            Map newMap = mNewMapModal.GetMap();
            gMapEditor.LoadMap(newMap);
        }

        ImGui::EndPopup();
    }

    gTileSetToolbar.Draw();
    gMapEditor.Draw();
    gToolbar.Draw();

    mLoadMapDialog.Display();
    mSaveMapDialog.Display();

    if(mLoadMapDialog.HasSelected())
    {
        std::ifstream file(mLoadMapDialog.GetSelected().string(), std::ios::binary);
        std::vector<uint8_t> bytes(std::istreambuf_iterator<char>(file), {});
        file.close();

        std::error_code ec;
        auto map = alpaca::deserialize<Map>(bytes, ec);
        if (ec) {
            std::cout << "Error loading map: " << ec.message() << std::endl;
        } else {
            gMapEditor.LoadMap(map);
        }
        mLoadMapDialog.ClearSelected();
    }

    if (mSaveMapDialog.HasSelected()) {
        std::vector<uint8_t> bytes;
        auto bytes_written = alpaca::serialize(gMapEditor.GetMap(), bytes);

        std::ofstream file(mSaveMapDialog.GetSelected().string(), std::ios::binary);
        file.write(reinterpret_cast<const char*>(bytes.data()), bytes_written);
        file.close();
        mSaveMapDialog.ClearSelected();
    }
}
