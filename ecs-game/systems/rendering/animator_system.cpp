#include "animator_system.h"
#include "../../data/camera.h"
#include "../../base/coordinator.hpp"
#include "../../components/animation_component.h"
#include "../../components/sprite_component.h"

extern Coordinator gCoordinator;
extern Camera gCamera;

std::shared_ptr<AnimatorSystem> AnimatorSystem::Init()
{
    Signature animatorSystemSignature;
    animatorSystemSignature.set(gCoordinator.GetComponentType<AnimationComponent>(), true);
    animatorSystemSignature.set(gCoordinator.GetComponentType<SpriteComponent>(), true);
    return gCoordinator.RegisterSystem<AnimatorSystem>(animatorSystemSignature);
}

AnimatorSystem::AnimatorSystem() {
    mName = "AnimatorSystem";
}

void AnimatorSystem::_Update(float deltaTime)
{
    for (auto entity : mEntities)
    {
        auto& animation = gCoordinator.GetComponent<AnimationComponent>(entity);
        auto& sprite = gCoordinator.GetComponent<SpriteComponent>(entity);
        
        sprite.textureName = animation.textureName;

        if (animation.playing) {
            float currentTime = SDL_GetTicks();

            if (currentTime - animation.lastFrameTime > 1000 / animation.fps) {
                animation.currentFrame += 1;
                animation.lastFrameTime = currentTime;
                
                if (animation.currentFrame >= animation.frameCount) {
                    if (animation.loop) {
                        animation.currentFrame = 0;
                    } else {
                        animation.playing = false;
                    }
                }

            }
        }
        
        sprite.y = animation.currentFrame * sprite.height;
    }
}