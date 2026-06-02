#pragma once

#include "../../base/system.h"

class ItemSystem : public System
{

    public:
    ItemSystem();
    static std::shared_ptr<ItemSystem> Init();
    void _Update(float deltaTime) override;
};