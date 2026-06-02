#pragma once

#include "imgui.h"
#include "imguifilebrowser.h"
#include "new_map_modal.h"

class MainWindow {
    private:
        bool mShowNewMapModal = false;
        ImGui::FileBrowser mLoadMapDialog;
        ImGui::FileBrowser mSaveMapDialog;
        NewMapModal mNewMapModal;
    public:
        MainWindow();
        void Display();
};


