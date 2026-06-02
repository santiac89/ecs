#pragma once

#include "../../base/system.h"
#include "../../data/raycast_result.h"

class LookupPlayerSystem : public System {
    private:
    RayCastResult* RayCast(Entity entity, float angle);
    bool LineBoxCollides(float x0, float y0, float x1, float y1, float l, float t, float r, float b);

    public:
    static std::shared_ptr<LookupPlayerSystem> Init();
    LookupPlayerSystem();
    void _Update(float deltaTime) override;
};