#include "camera_focus_system.h"
#include "../../data/camera.h"
#include "../../base/coordinator.hpp"
#include "../../components/transform_component.h"
#include "../../components/camera_focus_component.h"

extern Coordinator gCoordinator;
extern Camera gCamera;

std::shared_ptr<CameraFocusSystem> CameraFocusSystem::Init()
{
    Signature cameraFocusSystemSignature;
    cameraFocusSystemSignature.set(gCoordinator.GetComponentType<CameraFocusComponent>(), true);
    cameraFocusSystemSignature.set(gCoordinator.GetComponentType<TransformComponent>(), true);
    return gCoordinator.RegisterSystem<CameraFocusSystem>(cameraFocusSystemSignature);
}

CameraFocusSystem::CameraFocusSystem() {
    mName = "CameraFocusSystem";
}

void CameraFocusSystem::_Update(float deltaTime)
{
    for (auto entity : mEntities)
    {
        auto& transform = gCoordinator.GetComponent<TransformComponent>(entity);
        gCamera.x = transform.x;
        gCamera.y = transform.y;
    }
}