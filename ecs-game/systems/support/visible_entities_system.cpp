#include "visible_entities_system.h"
#include "../../base/coordinator.hpp"
#include "../../components/transform_component.h"
#include "../../data/quadtree.hpp"
#include "../../data/camera.h"
#include "../../components/sprite_component.h"

extern Coordinator gCoordinator;
extern std::vector<Entity> gVisibleEntities;
extern Camera gCamera;

std::shared_ptr<VisibleEntitiesSystem> VisibleEntitiesSystem::Init()
{
    Signature visibleEntitiesSystemSignature;
    visibleEntitiesSystemSignature.set(gCoordinator.GetComponentType<TransformComponent>(), true);
    visibleEntitiesSystemSignature.set(gCoordinator.GetComponentType<SpriteComponent>(), true);
    return gCoordinator.RegisterSystem<VisibleEntitiesSystem>(visibleEntitiesSystemSignature);
}

VisibleEntitiesSystem::VisibleEntitiesSystem()
{
    mName = "VisibleEntitiesSystem";
}

void VisibleEntitiesSystem::_Update(float deltaTime)
{
    gVisibleEntities.clear();

    for (auto entity : mEntities) {
        auto &transform = gCoordinator.GetComponent<TransformComponent>(entity);
        

        if (transform.x < gCamera.getCameraMinX() - 64 || transform.x > gCamera.getCameraMaxX() + 64 || transform.y < gCamera.getCameraMinY() - 64 || transform.y > gCamera.getCameraMaxY() + 64) {
            continue;
        } else {
            gVisibleEntities.push_back(entity);
        }
    }

    return;
}