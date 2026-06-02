#pragma once

#include "../../base/system.h"

class FollowPlayerSystem : public System
{
    
    public:
    static std::shared_ptr<FollowPlayerSystem> Init();
    FollowPlayerSystem();
    void _Update(float deltaTime) override; 
};