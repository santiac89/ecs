#pragma once

#include "../../base/system.h"

class TimeSystem : public System {

    public:
    static std::shared_ptr<TimeSystem> Init();
    TimeSystem();
    void _Update(float deltaTime) override;
};