#include "follow_player_system.h"
#include "../../base/coordinator.hpp"
#include "../../components/item_component.h"
#include "../../components/collision_box_component.h"
#include "../../components/transform_component.h"
#include "../../components/follow_player_component.h"
#include "../../components/velocity_component.h"

extern Coordinator gCoordinator;
extern Entity gPlayer;

std::shared_ptr<FollowPlayerSystem> FollowPlayerSystem::Init()
{
    Signature itemSystemSignature;
    itemSystemSignature.set(gCoordinator.GetComponentType<FollowPlayerComponent>(), true);
    itemSystemSignature.set(gCoordinator.GetComponentType<TransformComponent>(), true);
    itemSystemSignature.set(gCoordinator.GetComponentType<VelocityComponent>(), true);
    return gCoordinator.RegisterSystem<FollowPlayerSystem>(itemSystemSignature);
}

FollowPlayerSystem::FollowPlayerSystem()
{
    mName = "FollowPlayerSystem";
}

void FollowPlayerSystem::_Update(float deltaTime)
{
    for (auto entity : mEntities)
    {
        auto& playerTransform = gCoordinator.GetComponent<TransformComponent>(gPlayer);
        auto& velocity = gCoordinator.GetComponent<VelocityComponent>(entity);
        auto& followPlayer = gCoordinator.GetComponent<FollowPlayerComponent>(entity);
        auto& transform = gCoordinator.GetComponent<TransformComponent>(entity);

        float distanceX = playerTransform.x - transform.x;
        float distanceY = playerTransform.y - transform.y;

        if (distanceX > 0) {
            velocity.x = followPlayer.speed;
        }

        if (distanceY > 0) {
            velocity.y = followPlayer.speed;
        }

        if (distanceX < 0) {
            velocity.x = -followPlayer.speed;
        }

        if (distanceY < 0) {
            velocity.y = -followPlayer.speed;
        }
        
    }
}