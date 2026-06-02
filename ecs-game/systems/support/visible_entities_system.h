#pragma once

#include "../../base/system.h"

class VisibleEntitiesSystem : public System
{
    
    public:
    static std::shared_ptr<VisibleEntitiesSystem> Init();
    VisibleEntitiesSystem();
    void _Update(float deltaTime) override; 
};