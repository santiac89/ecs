#pragma once

#include "../../base/system.h"

class ProjectileSystem : public System {
    public:
        ProjectileSystem();
        static std::shared_ptr<ProjectileSystem> Init();
    private:
        void _Update(float deltaTime);
};