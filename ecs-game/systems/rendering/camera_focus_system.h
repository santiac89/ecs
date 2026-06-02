#pragma once

#include "../../base/system.h"

class CameraFocusSystem : public System
{
    
    public:
    static std::shared_ptr<CameraFocusSystem> Init();
    CameraFocusSystem();
    void _Update(float deltaTime) override; 
};