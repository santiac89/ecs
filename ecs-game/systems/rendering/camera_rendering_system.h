#pragma once

#include "../../base/system.h"

class CameraRenderingSystem : public System
{
    
    public:
    static std::shared_ptr<CameraRenderingSystem> Init();
    CameraRenderingSystem();
    void _Update(float deltaTime) override; 
};