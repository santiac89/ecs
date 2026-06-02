#pragma once

#include "../../base/system.h"
#include "../../data/collision_tag.h"
#include "../../data/collision_mask.h"
#include <unordered_map>

class SatCollisionSystem : public System
{

    public:
        SatCollisionSystem();
        static std::shared_ptr<SatCollisionSystem> Init();
        void _Update(float deltaTime) override;

    private:
        bool CheckCollision(Entity entity, Entity otherEntity);
        std::unordered_map<CollisionTag, CollisionMask> mCollisionTable;

};