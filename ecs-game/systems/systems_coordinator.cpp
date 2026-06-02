#include "systems_coordinator.h"

#include "../systems/physics/sat_collision_system.h"
#include "../systems/player/player_controller_system.h"
#include "../systems/rendering/camera_rendering_system.h"
#include "../systems/rendering/debug_rendering_system.h"
#include "../systems/rendering/camera_focus_system.h"
#include "../systems/physics/collision_resolution_system.h"
#include "../systems/physics/velocity_system.h"
#include "../systems/rendering/animator_system.h"
#include "../systems/enemy/follow_player_system.h"
#include "../systems/support/entities_map_system.h"
#include "../systems/enemy/patrol_system.h"
#include "support/entities_cleanup_system.h"

SystemsCoordinator::SystemsCoordinator() {
}

void SystemsCoordinator::Init() {
    RegisterFixedUpdateSystems();
    RegisterUpdateSystems();
}

void SystemsCoordinator::RegisterFixedUpdateSystems() {
      // FixedUpdate Systems
      auto animatorSystem = AnimatorSystem::Init();

      auto cameraRenderingSystem = CameraRenderingSystem::Init();
      auto cameraFocusSystem = CameraFocusSystem::Init();
      auto debugRenderingSystem = DebugRenderingSystem::Init();
  
      mRenderSystems.push_back(animatorSystem);
      mRenderSystems.push_back(cameraFocusSystem);
      mRenderSystems.push_back(cameraRenderingSystem);
    //   mRenderSystems.push_back(debugRenderingSystem);
}

void SystemsCoordinator::RegisterUpdateSystems() {

    // Update Systems
    // auto collisionSystem = CollisionSystem::Init();
    // auto sweptAABBCollisionSystem = SweptAABBCollisionSystem::Init();
    // auto itemSystem = ItemSystem::Init();
    auto followPlayerSystem = FollowPlayerSystem::Init();
    // auto lookupPlayerSystem = LookupPlayerSystem::Init();
    auto playerControllerSystem = PlayerControllerSystem::Init();
    // auto visibleEntitiesSystem = VisibleEntitiesSystem::Init();
    auto patrolSystem = PatrolSystem::Init();
    
    auto satCollisionSystem = SatCollisionSystem::Init();
    auto collisionResolutionSystem = CollisionResolutionSystem::Init();
    auto velocitySystem = VelocitySystem::Init();
    auto entitiesMapSystem = EntitiesMapSystem::Init();
    auto entityCleanUpSystem = EntitiesCleanupSystem::Init();

    mPhysicsSystems.push_back(playerControllerSystem);
    mPhysicsSystems.push_back(velocitySystem);
    mPhysicsSystems.push_back(satCollisionSystem);
    mPhysicsSystems.push_back(collisionResolutionSystem);
    // mPhysicsSystems.push_back(visibleEntitiesSystem);
    mPhysicsSystems.push_back(entityCleanUpSystem);
    mPhysicsSystems.push_back(entitiesMapSystem);
    mPhysicsSystems.push_back(followPlayerSystem);
    mPhysicsSystems.push_back(patrolSystem);

    // mPhysicsSystems.push_back(lookupPlayerSystem);
}

void SystemsCoordinator::PhysicsUpdate(float dt) {
    for (auto system : mPhysicsSystems) {
        system->Update(dt);
    }
}

void SystemsCoordinator::RenderUpdate(float dt) {
    for (auto system : mRenderSystems) {
        system->Update(dt);
    }
}
