#pragma once

#include "../../base/system.h"

class AnimatorSystem : public System
{
    
    public:
    static std::shared_ptr<AnimatorSystem> Init();
    AnimatorSystem();
    void _Update(float deltaTime) override; 
};