#pragma once

#include "../../base/system.h"

class PatrolSystem : public System
{
    
    public:
    static std::shared_ptr<PatrolSystem> Init();
    PatrolSystem();
    void _Update(float deltaTime) override; 
};