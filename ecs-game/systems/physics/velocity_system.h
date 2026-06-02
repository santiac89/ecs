#pragma once

#include "../../base/system.h"

class VelocitySystem : public System
{
    public:
        VelocitySystem();
        static std::shared_ptr<VelocitySystem> Init();

    private:
        void _Update(float deltaTime) override;
};