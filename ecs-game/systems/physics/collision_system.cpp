#include <iostream>
#include "collision_system.h"

#include "../../base/coordinator.hpp"
#include "../../components/transform_component.h"
#include "../../components/collision_box_component.h"
#include "../../data/camera.h"
#include "../../data/collision.h"

extern Coordinator gCoordinator;
extern std::vector<Collision> gCollisions;

std::shared_ptr<CollisionSystem> CollisionSystem::Init()
{
    Signature collisionSystemSignature;
    collisionSystemSignature.set(gCoordinator.GetComponentType<CollisionBoxComponent>(), true);
    collisionSystemSignature.set(gCoordinator.GetComponentType<TransformComponent>(), true);
    return gCoordinator.RegisterSystem<CollisionSystem>(collisionSystemSignature);
}

CollisionSystem::CollisionSystem()
{
    mCollisionTable.insert({PLAYER, CollisionMask(1 << WALL | 1 << ENEMY | 1 << PROJECTILE | 1 << ITEM)});
    mCollisionTable.insert({WALL, CollisionMask(1 << PLAYER | 1 << ENEMY)});
    mCollisionTable.insert({ENEMY, CollisionMask(1 << PLAYER | 1 << PROJECTILE | 1 << WALL)});
    mCollisionTable.insert({PROJECTILE, CollisionMask(1 << PLAYER | 1 << ENEMY)});
    mCollisionTable.insert({ITEM, CollisionMask(1 << PLAYER)});
    mName = "CollisionSystem";
}

void CollisionSystem::CheckCollision(Entity entity, Entity otherEntity)
{
    auto& transform = gCoordinator.GetComponent<TransformComponent>(entity);
    auto& collisionBox = gCoordinator.GetComponent<CollisionBoxComponent>(entity);
    auto& collisionMask = mCollisionTable[collisionBox.tag];

    auto& otherTransform = gCoordinator.GetComponent<TransformComponent>(otherEntity);
    auto& otherCollisionBox = gCoordinator.GetComponent<CollisionBoxComponent>(otherEntity);
    auto& otherCollisionMask = mCollisionTable[otherCollisionBox.tag];

    if (!otherCollisionMask.test(collisionBox.tag) && !collisionMask.test(otherCollisionBox.tag))
    {
        return;
    }

    // Calculate the bounds of both collision boxes
    float left1 = transform.x + collisionBox.x;
    float right1 = left1 + collisionBox.width;
    float top1 = transform.y + collisionBox.y;
    float bottom1 = top1 + collisionBox.height;

    float left2 = otherTransform.x + otherCollisionBox.x;
    float right2 = left2 + otherCollisionBox.width;
    float top2 = otherTransform.y + otherCollisionBox.y;
    float bottom2 = top2 + otherCollisionBox.height;

    // Check for AABB collision: no overlap means no collision
    if (left1 <= right2 && right1 >= left2 && top1 <= bottom2 && bottom1 >= top2)
    {

         // Calculate overlap on each axis
        float overlapX = std::min(right1, right2) - std::max(left1, left2);
        float overlapY = std::min(bottom1, bottom2) - std::max(top1, top2);

        // Determine which side collided based on smallest overlap
        if (overlapX <= overlapY) {
            // Horizontal collision (left or right)
            if (left1 < left2) {
                gCollisions.push_back({entity, otherEntity, 1, 0, overlapX});
                gCollisions.push_back({otherEntity, entity, -1, 0, overlapX});
            } else {
                gCollisions.push_back({entity, otherEntity, -1, 0, overlapX});
                gCollisions.push_back({otherEntity, entity, 1, 0, overlapX});
            }
        } else {
            // Vertical collision (top or bottom)
            if (top1 < top2) {
                gCollisions.push_back({entity, otherEntity, 0, 1, overlapY});
                gCollisions.push_back({otherEntity, entity, 0, -1, overlapY});
            } else {
                gCollisions.push_back({entity, otherEntity, 0, -1, overlapY});
                gCollisions.push_back({otherEntity, entity, 0, 1, overlapY});
            }
        }

    }
}

extern Camera gCamera;

void CollisionSystem::_Update(float deltaTime)
{
    std::set<Entity> checked;

    for (auto entity : mEntities)
    {
        if (checked.find(entity) != checked.end()) continue;

        auto& transform = gCoordinator.GetComponent<TransformComponent>(entity);
        auto& collisionBox = gCoordinator.GetComponent<CollisionBoxComponent>(entity);

        if (
            transform.x + collisionBox.x + collisionBox.width < gCamera.getCameraMinX() || 
            transform.x + collisionBox.x > gCamera.getCameraMaxX() || 
            transform.y + collisionBox.y + collisionBox.height < gCamera.getCameraMinY() || 
            transform.y + collisionBox.y > gCamera.getCameraMaxY()) {
            continue;
        }

        for (auto otherEntity : mEntities) {
            if (entity == otherEntity) continue;
            if (checked.find(otherEntity) != checked.end()) continue;

            auto& otherTransform = gCoordinator.GetComponent<TransformComponent>(otherEntity);
            auto& otherCollisionBox = gCoordinator.GetComponent<CollisionBoxComponent>(otherEntity);

            if (
                otherTransform.x + otherCollisionBox.x + otherCollisionBox.width < gCamera.getCameraMinX() || 
                otherTransform.x + otherCollisionBox.x > gCamera.getCameraMaxX() || 
                otherTransform.y + otherCollisionBox.y + otherCollisionBox.height < gCamera.getCameraMinY() || 
                otherTransform.y + otherCollisionBox.y > gCamera.getCameraMaxY()) {
                continue;
            }

            CheckCollision(entity, otherEntity);
            // checked.insert(otherEntity);
        }

        checked.insert(entity);
    }
}