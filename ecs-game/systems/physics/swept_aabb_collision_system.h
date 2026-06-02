#pragma once

#include "../../base/system.h"
#include "../../data/collision_tag.h"
#include "../../data/collision_mask.h"
#include <unordered_map>

class SweptAABBCollisionSystem : public System
{

    public:
        SweptAABBCollisionSystem();
        static std::shared_ptr<SweptAABBCollisionSystem> Init();
        void _Update(float deltaTime) override;

    private:
        void CheckCollision(Entity entity, Entity otherEntity);
        std::unordered_map<CollisionTag, CollisionMask> mCollisionTable;

};