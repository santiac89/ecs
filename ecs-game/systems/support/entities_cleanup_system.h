#pragma once

#include "../../base/system.h"

class EntitiesCleanupSystem : public System {


    public:
    static std::shared_ptr<EntitiesCleanupSystem> Init();
    EntitiesCleanupSystem();
    void _Update(float deltaTime) override;
};
