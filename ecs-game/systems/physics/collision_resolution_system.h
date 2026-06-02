#pragma once

#include "../../base/system.h"

class CollisionResolutionSystem : public System {
    public:
        CollisionResolutionSystem();
        static std::shared_ptr<CollisionResolutionSystem> Init();
    private:
        void TriggerCollisionEvents();
        void ApplyTransformCorrections();
        void _Update(float deltaTime);
};