#include "entities_cleanup_system.h"
#include "../../base/coordinator.hpp"
#include "../../data/spatial_hash_table.hpp"

extern Coordinator gCoordinator;
extern SpatialHashTable gEntitiesSpatialHashTable;

std::shared_ptr<EntitiesCleanupSystem> EntitiesCleanupSystem::Init()
{
    Signature entitiesMapSystemSignature;
    return gCoordinator.RegisterSystem<EntitiesCleanupSystem>(entitiesMapSystemSignature);
}

EntitiesCleanupSystem::EntitiesCleanupSystem()
{
    mName = "EntitiesCleanupSystem";
}

void EntitiesCleanupSystem::_Update(float deltaTime)
{
  gCoordinator.CleanUp();
}
