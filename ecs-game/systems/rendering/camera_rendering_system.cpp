#include "camera_rendering_system.h"
#include "../../data/camera.h"
#include "../../base/coordinator.hpp"
#include "../../components/transform_component.h"
#include "../../components/sprite_component.h"
#include "../../base/texture_manager.hpp"

extern Coordinator gCoordinator;
extern Camera gCamera;
extern SDL_Renderer* gRenderer;
// extern std::vector<Entity> gVisibleEntities;
extern TextureManager gTextureManager;

std::shared_ptr<CameraRenderingSystem> CameraRenderingSystem::Init()
{
    Signature cameraRenderingSystemSignature;
    cameraRenderingSystemSignature.set(gCoordinator.GetComponentType<TransformComponent>(), true);
    cameraRenderingSystemSignature.set(gCoordinator.GetComponentType<SpriteComponent>(), true);
    return gCoordinator.RegisterSystem<CameraRenderingSystem>(cameraRenderingSystemSignature);
}

CameraRenderingSystem::CameraRenderingSystem() {
    mName = "CameraRenderingSystem";
}

void CameraRenderingSystem::_Update(float deltaTime)
{
    for (auto entity : mEntities)
    {
        auto& transform = gCoordinator.GetComponent<TransformComponent>(entity);
        
        if (!gCamera.IsVisible(transform.x, transform.y)) { 
            continue;
        }

        auto& sprite = gCoordinator.GetComponent<SpriteComponent>(entity);
        SDL_FRect rect = {sprite.x, sprite.y, sprite.width, sprite.height};
        SDL_FRect dest = {gCamera.WorldToScreenX(transform.x), gCamera.WorldToScreenY(transform.y), sprite.width * gCamera.zoom, sprite.height * gCamera.zoom};
        
        if (sprite.flipX) {
            dest.x += sprite.width * gCamera.zoom;
            dest.w = -sprite.width * gCamera.zoom;
        }

        if (sprite.flipY) {
            dest.y += sprite.height * gCamera.zoom;
            dest.h = -sprite.height * gCamera.zoom;
        }
        
        SDL_RenderTexture(gRenderer, gTextureManager.GetTexture(sprite.textureName), &rect, &dest);
    }
}