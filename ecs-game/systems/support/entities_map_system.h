#pragma once

#include "../../base/system.h"

class EntitiesMapSystem : public System {


    public:
    static std::shared_ptr<EntitiesMapSystem> Init();
    EntitiesMapSystem();
    void _Update(float deltaTime) override;
};