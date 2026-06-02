#pragma once

#include "../../base/system.h"

class DebugRenderingSystem : public System
{
    public:
    DebugRenderingSystem();
    static std::shared_ptr<DebugRenderingSystem> Init();
    void _Update(float deltaTime) override;

};