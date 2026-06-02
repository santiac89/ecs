#include "components.h"

#include "../base/coordinator.hpp"
#include "../components/sprite_component.h"
#include "../components/transform_component.h"
#include "../components/camera_focus_component.h"
#include "../components/collision_box_component.h"
#include "../components/player_controller_component.h"
#include "../components/tileset_component.h"
#include "../components/item_component.h"
#include "../components/velocity_component.h"
#include "../components/animation_component.h"
#include "../components/follow_player_component.h"
#include "../components/lookup_player_component.h"
#include "../components/patrol_component.h"
#include "../components/projectile_component.h"
#include "../components/weapon_component.h"

extern Coordinator gCoordinator;

void registerComponents() {
    gCoordinator.RegisterComponent<SpriteComponent>();
    gCoordinator.RegisterComponent<TransformComponent>();
    gCoordinator.RegisterComponent<CameraFocusComponent>();
    gCoordinator.RegisterComponent<CollisionBoxComponent>();
    gCoordinator.RegisterComponent<PlayerControllerComponent>();
    gCoordinator.RegisterComponent<TilesetComponent>();
    gCoordinator.RegisterComponent<ItemComponent>();
    gCoordinator.RegisterComponent<VelocityComponent>();
    gCoordinator.RegisterComponent<AnimationComponent>();
    gCoordinator.RegisterComponent<FollowPlayerComponent>();
    gCoordinator.RegisterComponent<LookupPlayerComponent>();
    gCoordinator.RegisterComponent<PatrolComponent>();
    gCoordinator.RegisterComponent<ProjectileComponent>();
    gCoordinator.RegisterComponent<WeaponComponent>();

}