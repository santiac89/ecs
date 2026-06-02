#pragma once

#include "../../base/system.h"
#include "../../components/animation_component.h"
#include "../../components/velocity_component.h"
#include <SDL3/SDL.h>

class PlayerControllerSystem : public System
{
    private:
        void _Animate(Entity entity, AnimationComponent &animation, VelocityComponent &velocity);
        void _Update(float deltaTime) override;
        void _Shoot(float bulletVelocity, float originX, float originY, float directionX, float directionY);
    public:
        static std::shared_ptr<PlayerControllerSystem> Init();
        PlayerControllerSystem();
};  