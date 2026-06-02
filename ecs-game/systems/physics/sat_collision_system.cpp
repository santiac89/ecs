#include "sat_collision_system.h"

#include "../../base/coordinator.hpp"
#include "../../components/transform_component.h"
#include "../../components/collision_box_component.h"
#include "../../data/collision.h"
#include "../../components/velocity_component.h"
#include "../../data/spatial_hash_table.hpp"
#include <SDL3/SDL.h>

extern Coordinator gCoordinator;
extern std::vector<Collision> gCollisions;
extern SpatialHashTable gEntitiesSpatialHashTable;
extern SpatialHashTable gMapSpatialHashTable;

std::shared_ptr<SatCollisionSystem> SatCollisionSystem::Init()
{
    Signature satCollisionSystemSignature;
    satCollisionSystemSignature.set(gCoordinator.GetComponentType<CollisionBoxComponent>(), true);
    satCollisionSystemSignature.set(gCoordinator.GetComponentType<TransformComponent>(), true);
    satCollisionSystemSignature.set(gCoordinator.GetComponentType<VelocityComponent>(), true);
    return gCoordinator.RegisterSystem<SatCollisionSystem>(satCollisionSystemSignature);
}

SatCollisionSystem::SatCollisionSystem()
{
    mCollisionTable.insert({PLAYER, CollisionMask(1 << WALL | 1 << ENEMY | 1 << ITEM)});
    mCollisionTable.insert({WALL, CollisionMask(1 << PLAYER | 1 << ENEMY | 1 << PROJECTILE)});
    mCollisionTable.insert({ENEMY, CollisionMask(1 << PLAYER | 1 << PROJECTILE | 1 << WALL)});
    mCollisionTable.insert({PROJECTILE, CollisionMask(1 << ENEMY | 1 << WALL)});
    mCollisionTable.insert({ITEM, CollisionMask(1 << PLAYER)});
    mName = "SatCollisionSystem";
}

bool SatCollisionSystem::CheckCollision(Entity entity, Entity otherEntity)
{
    auto& transform = gCoordinator.GetComponent<TransformComponent>(entity);
    auto& collisionBox = gCoordinator.GetComponent<CollisionBoxComponent>(entity);
    auto& collisionMask = mCollisionTable[collisionBox.tag];

    auto& otherTransform = gCoordinator.GetComponent<TransformComponent>(otherEntity);
    auto& otherCollisionBox = gCoordinator.GetComponent<CollisionBoxComponent>(otherEntity);
    auto& otherCollisionMask = mCollisionTable[otherCollisionBox.tag];

    if (!otherCollisionMask.test(collisionBox.tag) && !collisionMask.test(otherCollisionBox.tag))
    {
        return false;
    }
    
    float entityXMin = transform.x + collisionBox.x;
    float entityXMax = entityXMin + collisionBox.width;
    float otherEntityXMin = otherTransform.x + otherCollisionBox.x;
    float otherEntityXMax = otherEntityXMin + otherCollisionBox.width;

    float entityYMin = transform.y + collisionBox.y;
    float entityYMax = entityYMin + collisionBox.height;
    float otherEntityYMin = otherTransform.y + otherCollisionBox.y;
    float otherEntityYMax = otherEntityYMin + otherCollisionBox.height;

    float overlapX = std::min(entityXMax, otherEntityXMax) - std::max(entityXMin, otherEntityXMin);
    float overlapY = std::min(entityYMax, otherEntityYMax) - std::max(entityYMin, otherEntityYMin);

    if (overlapX > 0 && overlapY > 0) {
        int directionX = 0;
        int directionY = 0;
        float depth = overlapX < overlapY ? overlapX : overlapY;
        
        if (overlapX < overlapY) {
            directionX = entityXMin < otherEntityXMin ? 1 : -1;
        } else {
            directionY = entityYMin < otherEntityYMin ? 1 : -1;
        }

        gCollisions.push_back({entity, otherEntity, directionX, directionY, depth});
        gCollisions.push_back({otherEntity, entity, -directionX, -directionY, depth});

        return true;

    }

    return false;
}

void SatCollisionSystem::_Update(float deltaTime)
{
    for (auto entity : mEntities)
    {
        auto &transform = gCoordinator.GetComponent<TransformComponent>(entity);
        auto nearEntities = gEntitiesSpatialHashTable.GetNear(transform.x, transform.y, 32);

        for (auto otherEntity : nearEntities) {
            if (entity == otherEntity) continue;
            CheckCollision(entity, otherEntity);
        }

        auto nearMapEntities = gMapSpatialHashTable.GetNear(transform.x, transform.y, 32);

        for (auto otherEntity : nearMapEntities) {
            CheckCollision(entity, otherEntity);
        }
    }
}
