#include "patrol_system.h"
#include "../../base/coordinator.hpp"
#include "../../components/item_component.h"
#include "../../components/collision_box_component.h"
#include "../../components/transform_component.h"
#include "../../components/follow_player_component.h"
#include "../../components/velocity_component.h"
#include "../../components/patrol_component.h"

extern Coordinator gCoordinator;
extern Entity gPlayer;

std::shared_ptr<PatrolSystem> PatrolSystem::Init()
{
    Signature itemSystemSignature;
    itemSystemSignature.set(gCoordinator.GetComponentType<TransformComponent>(), true);
    itemSystemSignature.set(gCoordinator.GetComponentType<VelocityComponent>(), true);
    itemSystemSignature.set(gCoordinator.GetComponentType<PatrolComponent>(), true);
    return gCoordinator.RegisterSystem<PatrolSystem>(itemSystemSignature);
}

PatrolSystem::PatrolSystem()
{
    mName = "PatrolSystem";
}

void PatrolSystem::_Update(float deltaTime)
{
    for (auto entity : mEntities)
    {
        auto& velocity = gCoordinator.GetComponent<VelocityComponent>(entity);
        auto& transform = gCoordinator.GetComponent<TransformComponent>(entity);

     
        
    }
}