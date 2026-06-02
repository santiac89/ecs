#include "item_system.h"
#include "../../base/coordinator.hpp"
#include "../../components/item_component.h"
#include "../../components/collision_box_component.h"
#include "../../components/transform_component.h"

extern Coordinator gCoordinator;

std::shared_ptr<ItemSystem> ItemSystem::Init()
{
    Signature itemSystemSignature;
    itemSystemSignature.set(gCoordinator.GetComponentType<ItemComponent>(), true);
    itemSystemSignature.set(gCoordinator.GetComponentType<CollisionBoxComponent>(), true);
    itemSystemSignature.set(gCoordinator.GetComponentType<TransformComponent>(), true);
    return gCoordinator.RegisterSystem<ItemSystem>(itemSystemSignature);
}

ItemSystem::ItemSystem()
{
    mName = "ItemSystem";
}

void ItemSystem::_Update(float deltaTime)
{
    for (auto i = 0; i < mEntities.size(); i++)
    {
        auto entity = *std::next(mEntities.begin(), i);
        auto& item = gCoordinator.GetComponent<ItemComponent>(entity);
        auto& collisionBox = gCoordinator.GetComponent<CollisionBoxComponent>(entity);
        auto& transform = gCoordinator.GetComponent<TransformComponent>(entity);
    }
}