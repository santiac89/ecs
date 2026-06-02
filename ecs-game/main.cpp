#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_timer.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <vector>

#include "data/collision_tag.h"
#include "entities/load_map.h"
#include "entities/player_entity.h"
#include "entities/map_entity.h"
#include "base/coordinator.hpp"
#include "components/components.h"

#include "data/camera.h"
#include "components/sprite_component.h"
#include "components/transform_component.h"
#include "components/velocity_component.h"
#include "components/collision_box_component.h"
#include "systems/systems_coordinator.h"
#include "data/collision.h"

#include "base/texture_manager.hpp"
#include "data/spatial_hash_table.hpp"

float PHYSICS_FPS = 240.0f;
float PHYSICS_DT = (1000 / PHYSICS_FPS);

Coordinator gCoordinator;

float windowWidth = 16 * 32;
float windowHeight = 16 * 32;

SDL_Window* gWindow;
SDL_Renderer* gRenderer;
Camera gCamera(windowWidth, windowHeight);
TextureManager gTextureManager;
TTF_TextEngine *gTextEngine;
TTF_Font *gFont;

Entity gPlayer;
std::vector<Collision> gCollisions;
std::vector<Entity> gVisibleEntities;
SpatialHashTable gEntitiesSpatialHashTable(32, 100);
SpatialHashTable gMapSpatialHashTable(32, 100);
SystemsCoordinator gSystemsCoordinator;

int main() {
    std::cout << "TEST" << std::endl;
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) == false) {
        std::cout << "SDL could not initialize! SDL_Error: " << SDL_GetError() << std::endl;
        return 1;
    }

    if (TTF_Init() == false) {
        std::cout << "TTF could not initialize! SDL_Error: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    // Create window
    gWindow = SDL_CreateWindow("Hello SDL!", 
                                        windowWidth, windowHeight,
                                        SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
    if (!gWindow) {
        std::cout << "Window could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    // Main loop flag
    bool quit = false;

    // Event handler
    SDL_Event e;
    gRenderer = SDL_CreateRenderer(gWindow, NULL);
    gTextEngine = TTF_CreateRendererTextEngine(gRenderer);
    gFont = TTF_OpenFont("./assets/arial.ttf", 16);

    if (!gTextEngine) {
        std::cout << "Text engine could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    if (!gFont) {
        std::cout << "Font could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }
    

    if (!gRenderer) {
        std::cout << "Renderer could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    gCoordinator.Init();
    registerComponents();
    gSystemsCoordinator.Init();
    
    Map map = LoadMap("assets/map5.bin");
    gPlayer = CreatePlayerEntity(map);
    CreateMapEntities(map);

    SDL_Texture* enemyTexture = IMG_LoadTexture(gRenderer, "assets/enemy.png");
    gTextureManager.SetTexture("enemy", enemyTexture);

    SDL_Texture* bulletTexture = IMG_LoadTexture(gRenderer, "assets/bullet.png");
    gTextureManager.SetTexture("bullet", bulletTexture);

    Entity gEnemy = gCoordinator.CreateEntity();
    gCoordinator.AddComponent<SpriteComponent>(gEnemy, SpriteComponent{"enemy", 0, 0, 16, 16, 0});
    gCoordinator.AddComponent<TransformComponent>(gEnemy, TransformComponent{420, 450, 0, 0});
    gCoordinator.AddComponent<CollisionBoxComponent>(gEnemy, CollisionBoxComponent{
        gEnemy, 
        0, 
        0, 
        16, 
        16, 
        ENEMY,
        false,
        [](Coordinator* coord, Collision coll) {
          auto &remoteColl = coord->GetComponent<CollisionBoxComponent>(coll.remote);
          if (remoteColl.tag == PROJECTILE) {
            coord->DeferDestroyEntity(coll.local);
          }
        }
    });
    // gCoordinator.AddComponent<FollowPlayerComponent>(gEnemy, FollowPlayerComponent{.speed = 50.0f});
    gCoordinator.AddComponent<VelocityComponent>(gEnemy, VelocityComponent{0, 0});
    // gCoordinator.AddComponent<LookupPlayerComponent>(gEnemy, LookupPlayerComponent{0});

    float currentTime = 0;
    float frameTime = 0;
    float accumulator = 0;

    while (!quit) {
        uint64_t newTime = SDL_GetTicks();
        frameTime = newTime - currentTime;
        currentTime = newTime;
        accumulator += frameTime;

	while (accumulator >= PHYSICS_DT) {
            gSystemsCoordinator.PhysicsUpdate(PHYSICS_DT / 1000);
            accumulator -= PHYSICS_DT;
        }

	SDL_SetRenderDrawColor(gRenderer, 0, 0, 0, 255);
        SDL_RenderClear(gRenderer);
        gSystemsCoordinator.RenderUpdate(frameTime / 1000);


        TTF_Text* text = TTF_CreateText(gTextEngine, gFont, std::to_string(frameTime * 60).c_str(), 16);
        TTF_DrawRendererText(text, 0, 0);

        SDL_RenderPresent(gRenderer);
        gCoordinator.CleanUp();        

        // Handle events on queue
        if (SDL_PollEvent(&e) != 0) {
            // User requests quit
            if (e.type == SDL_EVENT_QUIT) {
                quit = true;
            }
        }
    }

    SDL_DestroyWindow(gWindow);
    SDL_Quit();

    return 0;
}
