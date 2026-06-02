#include "collision_resolution_system.h"

#include "../../base/coordinator.hpp"
#include "../../components/transform_component.h"
#include "../../components/collision_box_component.h"
#include "../../components/velocity_component.h"
#include "../../data/collision.h"
#include "correction.h"

extern Coordinator gCoordinator;
extern std::vector<Collision> gCollisions;

std::shared_ptr<CollisionResolutionSystem> CollisionResolutionSystem::Init()
{
    Signature collisionResolutionSystemSignature;
    return gCoordinator.RegisterSystem<CollisionResolutionSystem>(collisionResolutionSystemSignature);
}

CollisionResolutionSystem::CollisionResolutionSystem()
{
    mName = "CollisionResolutionSystem";
}

float magnitude(Correction correction) {
    return std::sqrt(std::pow(correction.x, 2) + std::pow(correction.y, 2));
}

void CollisionResolutionSystem::ApplyTransformCorrections() {
    std::unordered_map<Entity, Correction> corrections;

    for (auto collision : gCollisions)
    {
        auto local = collision.local;
        auto &localTransform = gCoordinator.GetComponent<TransformComponent>(local);
        auto& localCollisionBox = gCoordinator.GetComponent<CollisionBoxComponent>(local);

        if (localCollisionBox.isStatic) {
            continue;
        }

        Correction correction = { collision.directionX * -collision.depth, collision.directionY * -collision.depth };

        if (corrections.find(local) == corrections.end()) {
            corrections[local] = correction;
        } else  {
            Correction newCorrection = corrections[local];

            // if (std::abs(correction.x) > std::abs(newCorrection.x)) {
            //     newCorrection.x = correction.x;
            // }
            
            // if (std::abs(correction.y) > std::abs(newCorrection.y)) {
            //     newCorrection.y = correction.y;
            // }

            if (magnitude(correction) > magnitude(corrections[local])) {
                corrections[local] = correction;
            }
        }
    }

    for (auto& [entity, correction] : corrections) {
        auto& localTransform = gCoordinator.GetComponent<TransformComponent>(entity);
        auto& localCollisionBox = gCoordinator.GetComponent<CollisionBoxComponent>(entity);
        auto& localVelocity = gCoordinator.GetComponent<VelocityComponent>(entity);

        if (correction.x == 0.0f && correction.y == 0.0f) {
            continue;
        }

        localTransform.x += correction.x;
        localTransform.y += correction.y;
    }
}

void CollisionResolutionSystem::TriggerCollisionEvents() {
    
    std::unordered_map<Entity, bool> onCollisionCalled;

    for (auto collision : gCollisions)
    {
        auto& localCollisionBox = gCoordinator.GetComponent<CollisionBoxComponent>(collision.local);
        auto& remoteCollisionBox = gCoordinator.GetComponent<CollisionBoxComponent>(collision.remote);

        if (localCollisionBox.onCollision != nullptr && !onCollisionCalled[collision.local]) {
            localCollisionBox.onCollision(&gCoordinator, collision);
            onCollisionCalled[collision.local] = true;
        }

        if (remoteCollisionBox.onCollision != nullptr && !onCollisionCalled[collision.remote]) {
            remoteCollisionBox.onCollision(&gCoordinator, collision);
            onCollisionCalled[collision.remote] = true;
        }
    }
}

void CollisionResolutionSystem::_Update(float deltaTime)
{
    ApplyTransformCorrections();
    TriggerCollisionEvents();
    gCollisions.clear();
}
