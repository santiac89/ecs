#include "player_controller_system.h"
#include "../../base/coordinator.hpp"
#include "../../components/transform_component.h"
#include "../../components/player_controller_component.h"
#include "../../components/velocity_component.h"
#include "../../components/sprite_component.h"
#include "../../components/projectile_component.h"
#include "../../components/animation_component.h"
#include "../../components/weapon_component.h"
#include "../../components/collision_box_component.h"
#include <cmath>

extern Coordinator gCoordinator;

std::shared_ptr<PlayerControllerSystem> PlayerControllerSystem::Init()
{
    Signature playerControllerSystemSignature;
    playerControllerSystemSignature.set(gCoordinator.GetComponentType<TransformComponent>(), true);
    playerControllerSystemSignature.set(gCoordinator.GetComponentType<PlayerControllerComponent>(), true);
    playerControllerSystemSignature.set(gCoordinator.GetComponentType<VelocityComponent>(), true);
    return gCoordinator.RegisterSystem<PlayerControllerSystem>(playerControllerSystemSignature);
}

PlayerControllerSystem::PlayerControllerSystem()
{
    mName = "PlayerControllerSystem";
}

AnimationComponent walkDownAnimation = AnimationComponent{
    .textureName = "player_walk_down",
    .frameCount = 4,
    .fps = 10,
    .loop = true,
    .playing = true,
};

AnimationComponent walkUpAnimation = AnimationComponent{
    .textureName = "player_walk_up",
    .frameCount = 4,
    .fps = 10,
    .loop = true,
    .playing = true,
};

AnimationComponent walkLeftAnimation = AnimationComponent{
    .textureName = "player_walk_left",
    .frameCount = 2,
    .fps = 10,
    .loop = true,
    .playing = true,
};

void PlayerControllerSystem::_Animate(Entity entity, AnimationComponent &animation, VelocityComponent &velocity)
{
    animation.playing = velocity.x != 0 || velocity.y != 0;
        
    if (velocity.y == 0 && velocity.x != 0) {
        if (animation.textureName != "player_walk_left") {
            gCoordinator.ReplaceComponent(entity, walkLeftAnimation);
        }
    } else if (velocity.y > 0) {
        if (animation.textureName != "player_walk_down") {
            gCoordinator.ReplaceComponent(entity, walkDownAnimation);
        }
    } else if (velocity.y < 0) {
        if (animation.textureName != "player_walk_up") {
            gCoordinator.ReplaceComponent(entity, walkUpAnimation);
        }
    }
}

void PlayerControllerSystem::_Shoot(float bulletVelocity, float originX, float originY, float directionX, float directionY) {
    Entity bullet = gCoordinator.CreateEntity();
    gCoordinator.AddComponent<TransformComponent>(bullet, TransformComponent{originX, originY, 0, 0});
    gCoordinator.AddComponent<SpriteComponent>(bullet, SpriteComponent{"bullet", 0, 0, 8, 8, 0});
    gCoordinator.AddComponent<ProjectileComponent>(bullet, ProjectileComponent{ bulletVelocity });
    gCoordinator.AddComponent<CollisionBoxComponent>(bullet, CollisionBoxComponent{ bullet, 2, 2, 4, 4, PROJECTILE, false, 
      [](Coordinator* coord, Collision coll) {
        coord->DeferDestroyEntity(coll.local); 
      } 
    });

    auto velocityComponent = VelocityComponent{directionX, directionY};

    velocityComponent.x *= bulletVelocity;
    velocityComponent.y *= bulletVelocity;

    if (velocityComponent.x != 0 && velocityComponent.y != 0) {
        velocityComponent.x *= 1/std::sqrt(2);
        velocityComponent.y *= 1/std::sqrt(2);
    }

    gCoordinator.AddComponent<VelocityComponent>(bullet, velocityComponent);
}

void PlayerControllerSystem::_Update(float deltaTime)
{
    for (auto entity : mEntities)
    {
        auto& transform = gCoordinator.GetComponent<TransformComponent>(entity);
        auto& playerController = gCoordinator.GetComponent<PlayerControllerComponent>(entity);
        auto& velocity = gCoordinator.GetComponent<VelocityComponent>(entity);
        auto& sprite = gCoordinator.GetComponent<SpriteComponent>(entity);
        auto& animation = gCoordinator.GetComponent<AnimationComponent>(entity);
        auto& weapon = gCoordinator.GetComponent<WeaponComponent>(entity);
        auto& collisionBox = gCoordinator.GetComponent<CollisionBoxComponent>(entity);

        float speed = playerController.speed;

        auto keyboardState = SDL_GetKeyboardState(NULL);

        if (keyboardState[SDL_SCANCODE_W] || keyboardState[SDL_SCANCODE_S] || keyboardState[SDL_SCANCODE_A] || keyboardState[SDL_SCANCODE_D])
        {
            if (keyboardState[SDL_SCANCODE_W]) {               
                velocity.y = -speed;
            } else if (keyboardState[SDL_SCANCODE_S]) {
                velocity.y = speed;
            } else {
                velocity.y = 0;
            }

            if (keyboardState[SDL_SCANCODE_A]) {
                velocity.x = -speed;
                sprite.flipX = true;
            } else if (keyboardState[SDL_SCANCODE_D]) {
                velocity.x = speed;
                sprite.flipX = false;
            } else {
                velocity.x = 0;
            }
        } else {
            velocity.x = 0;
            velocity.y = 0;
            animation.playing = false;
            animation.currentFrame = 0;
        }

        if (velocity.x != 0 && velocity.y != 0) {
            velocity.x *= 1/std::sqrt(2);
            velocity.y *= 1/std::sqrt(2);
        }

        if (keyboardState[SDL_SCANCODE_K]) {
            if (weapon.CanFire(deltaTime) && !velocity.IsZero()) {
                float magnitude = std::sqrt(std::pow(velocity.x, 2) + std::pow(velocity.y, 2));
                float directionX = velocity.x / magnitude;
                float directionY = velocity.y / magnitude;

                if (directionX != 0 || directionY != 0) {
                    _Shoot(weapon.bulletVelocity, transform.x + collisionBox.width / 2, transform.y + collisionBox.height / 2, directionX, directionY);
                }
            }
        }

        _Animate(entity, animation, velocity);    
    }
}
