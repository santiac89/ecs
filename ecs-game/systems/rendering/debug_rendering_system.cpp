#include "debug_rendering_system.h"
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "../../base/coordinator.hpp"
#include "../../components/transform_component.h"
#include "../../data/camera.h"
#include "../../components/collision_box_component.h"
#include "../../data/quadtree.hpp"

extern Coordinator gCoordinator;
extern Camera gCamera;
extern SDL_Renderer* gRenderer;
extern TTF_TextEngine* gTextEngine;
extern TTF_Font* gFont;

std::shared_ptr<DebugRenderingSystem> DebugRenderingSystem::Init()
{
    Signature debugRenderingSystemSignature;
    debugRenderingSystemSignature.set(gCoordinator.GetComponentType<TransformComponent>(), true);
    debugRenderingSystemSignature.set(gCoordinator.GetComponentType<CollisionBoxComponent>(), true);
    return gCoordinator.RegisterSystem<DebugRenderingSystem>(debugRenderingSystemSignature);
}

DebugRenderingSystem::DebugRenderingSystem()
{
    mName = "DebugRenderingSystem";
}

void DebugRenderingSystem::_Update(float deltaTime)
{
    SDL_SetRenderDrawColor(gRenderer, 0, 255, 0, 255);
    SDL_FRect cameraRect = {0,0 , gCamera.width * gCamera.zoom, gCamera.height * gCamera.zoom};
    SDL_RenderRect(gRenderer, &cameraRect);

    for (auto entity : mEntities)
    {
        auto& collisionBox = gCoordinator.GetComponent<CollisionBoxComponent>(entity);
        auto& transform = gCoordinator.GetComponent<TransformComponent>(entity);

        // if (collisionBox.isColliding) {
        //     SDL_SetRenderDrawColor(gRenderer, 0, 255, 0, 255);
        // } else {
        //     SDL_SetRenderDrawColor(gRenderer, 255, 0, 0, 255);
        // }

        SDL_FRect dest = {(transform.x - gCamera.x + gCamera.offsetX + collisionBox.x) * gCamera.zoom, (transform.y - gCamera.y + gCamera.offsetY + collisionBox.y) * gCamera.zoom, collisionBox.width * gCamera.zoom, collisionBox.height * gCamera.zoom};
        SDL_RenderRect(gRenderer, &dest);
        TTF_Text* text = TTF_CreateText(gTextEngine, gFont, std::to_string(entity).c_str(), 16);
        TTF_DrawRendererText(text, (transform.x - gCamera.x + gCamera.offsetX) * gCamera.zoom, (transform.y - gCamera.y + gCamera.offsetY) * gCamera.zoom);
    }

    
}