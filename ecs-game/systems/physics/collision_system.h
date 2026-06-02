#pragma once

#include "../../base/system.h"
#include "../../data/collision_tag.h"
#include "../../data/collision_mask.h"
#include <unordered_map>

class CollisionSystem : public System
{

    public:
        CollisionSystem();
        static std::shared_ptr<CollisionSystem> Init();
        void _Update(float deltaTime) override;

    private:
        void CheckCollision(Entity entity, Entity otherEntity);
        std::unordered_map<CollisionTag, CollisionMask> mCollisionTable;

};