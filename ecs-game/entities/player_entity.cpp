#include "player_entity.h"

#include <SDL3_image/SDL_image.h>
#include <cassert>

#include "../base/coordinator.hpp"
#include "../components/player_controller_component.h"
#include "../components/sprite_component.h"
#include "../components/transform_component.h"
#include "../components/camera_focus_component.h"
#include "../components/collision_box_component.h"
#include "../components/velocity_component.h"
#include "../components/animation_component.h"
#include "../components/weapon_component.h"
#include "../data/collision_tag.h"
#include "../base/texture_manager.hpp"
#include "../data/entity_config.h"

extern Coordinator gCoordinator;
extern SDL_Renderer* gRenderer;
extern TextureManager gTextureManager;

Entity CreatePlayerEntity(Map map)
{
    bool playerConfigFound = false;
    int playerX = 0;
    int playerY = 0;

    for (int x = 0; x < map.tiles.size(); x++) {
        for (int y = 0; y < map.tiles[x].size(); y++) {
            if (map.entities[x][y].type == ENTITY_TYPE_PLAYER) {
                playerConfigFound = true;
                playerX = x;
                playerY = y;
                break;                
            }
        }
        
        if (playerConfigFound) {
            break;
        }
    }
    
    if (!playerConfigFound) {
        assert(true && "No player config found in map");
    }
    
    Entity player = gCoordinator.CreateEntity();
    SDL_Texture* texture = IMG_LoadTexture(gRenderer, "assets/player_walk_down.png");
    SDL_Texture* texture_up = IMG_LoadTexture(gRenderer, "assets/player_walk_up.png");
    SDL_Texture* texture_left = IMG_LoadTexture(gRenderer, "assets/player_walk_left.png");

    gTextureManager.SetTexture("player_walk_down", texture);
    gTextureManager.SetTexture("player_walk_up", texture_up);
    gTextureManager.SetTexture("player_walk_left", texture_left);

    gCoordinator.AddComponent<PlayerControllerComponent>(player, PlayerControllerComponent{});
    gCoordinator.AddComponent<SpriteComponent>(player, SpriteComponent{"player_walk_down", 0, 0, 24, 24 });
    gCoordinator.AddComponent<TransformComponent>(player, TransformComponent{(float)playerX * map.tileset.tileSize, (float)playerY * map.tileset.tileSize, 0, 0});
    gCoordinator.AddComponent<CameraFocusComponent>(player, CameraFocusComponent{});
    gCoordinator.AddComponent<VelocityComponent>(player, VelocityComponent{0,0});
    
    gCoordinator.AddComponent<AnimationComponent>(player, AnimationComponent{
        .textureName = "player_walk_down",
        .frameCount = 4,
        .fps = 5,
        .loop = true,
        .playing = true,
        .currentFrame = 0,
    });

    gCoordinator.AddComponent<CollisionBoxComponent>(
        player, 
        CollisionBoxComponent{ 
            player, 
            4, 4, 16, 16,
            CollisionTag::PLAYER,
            false
        });

    gCoordinator.AddComponent<WeaponComponent>(player, WeaponComponent{
        .fireRate = 10,
        .damage = 10,
        .bulletVelocity = 300,
    });

    return player;
}