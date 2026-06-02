#include <iostream>
#include "projectile_system.h"

#include "../../base/coordinator.hpp"
#include "../../components/velocity_component.h"
#include "../../components/transform_component.h"
#include "../../components/collision_box_component.h"
#include "../../data/camera.h"
#include "../../data/collision.h"
#include "correction.h"

extern Coordinator gCoordinator;
extern std::vector<Collision> gCollisions;

std::shared_ptr<ProjectileSystem> ProjectileSystem::Init()
{
    Signature projectileSystemSignature;
    projectileSystemSignature.set(gCoordinator.GetComponentType<TransformComponent>(), true);
    projectileSystemSignature.set(gCoordinator.GetComponentType<CollisionBoxComponent>(), true);
    projectileSystemSignature.set(gCoordinator.GetComponentType<VelocityComponent>(), true);


    return gCoordinator.RegisterSystem<ProjectileSystem>(projectileSystemSignature);
}

ProjectileSystem::ProjectileSystem()
{
    mName = "ProjectileSystem";
}

void ProjectileSystem::_Update(float deltaTime)
{
    for (auto entity : mEntities) {

    }
}