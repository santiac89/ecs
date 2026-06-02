#include "time_system.h"
#include "../../base/coordinator.hpp"
#include "../../components/transform_component.h"
#include "../../data/quadtree.hpp"
#include "../../data/camera.h"
#include "../../components/sprite_component.h"
#include "../../components/velocity_component.h"
#include "../../data/spatial_hash_table.hpp"
#include "../../components/collision_box_component.h"

extern Coordinator gCoordinator;
extern SpatialHashTable gEntitiesSpatialHashTable;

std::shared_ptr<TimeSystem> TimeSystem::Init()
{
    Signature entitiesMapSystemSignature;
    return gCoordinator.RegisterSystem<TimeSystem>(entitiesMapSystemSignature);
}

TimeSystem::TimeSystem()
{
    mName = "TimeSystem";
}

void TimeSystem::_Update(float deltaTime)
{
    

    return;
}