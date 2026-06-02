#include "entities_map_system.h"
#include "../../base/coordinator.hpp"
#include "../../components/transform_component.h"
#include "../../components/velocity_component.h"
#include "../../data/spatial_hash_table.hpp"
#include "../../components/collision_box_component.h"

extern Coordinator gCoordinator;
extern SpatialHashTable gEntitiesSpatialHashTable;

std::shared_ptr<EntitiesMapSystem> EntitiesMapSystem::Init()
{
    Signature entitiesMapSystemSignature;
    entitiesMapSystemSignature.set(gCoordinator.GetComponentType<TransformComponent>(), true);
    entitiesMapSystemSignature.set(gCoordinator.GetComponentType<VelocityComponent>(), true);
    entitiesMapSystemSignature.set(gCoordinator.GetComponentType<CollisionBoxComponent>(), true);
    return gCoordinator.RegisterSystem<EntitiesMapSystem>(entitiesMapSystemSignature);
}

EntitiesMapSystem::EntitiesMapSystem()
{
    mName = "EntitiesMapSystem";
}

void EntitiesMapSystem::_Update(float deltaTime)
{
    gEntitiesSpatialHashTable.Reset();

    for (auto entity : mEntities) {
        auto &transform = gCoordinator.GetComponent<TransformComponent>(entity);
        auto &collisionBox = gCoordinator.GetComponent<CollisionBoxComponent>(entity);

        float x1 = transform.x + collisionBox.x;
        float x2 = x1 + collisionBox.width;
        float y1 = transform.y + collisionBox.y;
        float y2 = y1 + collisionBox.height;

        gEntitiesSpatialHashTable.Insert(x1, y1, entity);
        gEntitiesSpatialHashTable.Insert(x1, y2, entity);
        gEntitiesSpatialHashTable.Insert(x2, y1, entity);
        gEntitiesSpatialHashTable.Insert(x2, y2, entity);
    }

    gEntitiesSpatialHashTable.CalculateParticleMap();

    return;
}
