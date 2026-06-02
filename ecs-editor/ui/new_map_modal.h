#pragma once

#include <imgui.h>
#include "../entities/map.h"
#include "../ui/imguifilebrowser.h"

class NewMapModal {
    private:
        int mTilesWidth;
        int mTilesHeight;
        int mTileSize;
        std::string mTileSetFile;
        ImGui::FileBrowser mFileBrowser;
    public:
        NewMapModal();
        Map GetMap();
        bool Display();
};