#include "lookup_player_system.h"
#include "../../base/signature.h"
#include "../../base/coordinator.hpp"
#include "../../components/lookup_player_component.h"
#include "../../components/transform_component.h"
#include "../../components/collision_box_component.h"
#include "../../components/follow_player_component.h"
#include "../../data/camera.h"
#include "../../data/spatial_hash_table.hpp"
#include <vector>
#include <SDL3/SDL.h>

extern Coordinator gCoordinator;
extern Entity gPlayer;
extern SpatialHashTable gEntitiesSpatialHashTable;
extern SpatialHashTable gMapSpatialHashTable;
extern Camera gCamera;
extern SDL_Renderer* gRenderer;

std::shared_ptr<LookupPlayerSystem> LookupPlayerSystem::Init() {
    Signature lookupPlayerSystemSignature;
    lookupPlayerSystemSignature.set(gCoordinator.GetComponentType<LookupPlayerComponent>(), true);
    lookupPlayerSystemSignature.set(gCoordinator.GetComponentType<TransformComponent>(), true);
    return gCoordinator.RegisterSystem<LookupPlayerSystem>(lookupPlayerSystemSignature);

}

LookupPlayerSystem::LookupPlayerSystem() {
    mName = "LookupPlayerSystem";
}

bool LookupPlayerSystem::LineBoxCollides(float x0, float y0, float x1, float y1, float l, float t, float r, float b) {
    float xm = x1 - x0;
    float ym = y1 - y0;
    float tl = (l - x0) / xm;
    float tr = (r - x0) / xm;
    float tt = (t - y0) / ym;
    float tb = (b - y0) / ym;
    return std::max(0.0f, std::max(std::min(tl, tr), std::min(tt, tb))) < std::min(1.0f, std::min(std::max(tl, tr), std::max(tt, tb)));
}

void LookupPlayerSystem::_Update(float deltaTime) {

    std::vector<Entity> haveSeenPlayer;

    for (auto entity : mEntities) {
        // if (std::find(gVisibleEntities.begin(), gVisibleEntities.end(), entity) == gVisibleEntities.end()) {
        //     continue;
        // }

        auto& lookupPlayerComponent = gCoordinator.GetComponent<LookupPlayerComponent>(entity);

        lookupPlayerComponent.ticks += deltaTime;

        if (lookupPlayerComponent.ticks >= lookupPlayerComponent.update_every) {
            lookupPlayerComponent.ticks = 0;
            lookupPlayerComponent.angle += 1;
    
            if (lookupPlayerComponent.angle > 360) {
                lookupPlayerComponent.angle = 0;
            }
        }


        RayCastResult* result = RayCast(entity, lookupPlayerComponent.angle);

        if (result != NULL && result->hit == gPlayer) {
            haveSeenPlayer.push_back(entity);
        } 
    }

    for (auto entity: haveSeenPlayer) {
        gCoordinator.RemoveComponent<LookupPlayerComponent>(entity);
        gCoordinator.AddComponent<FollowPlayerComponent>(entity, FollowPlayerComponent{ 100});
    }

}

std::vector<Entity> GetNearTransforms(float fromX, float fromY, float maxDistance) {
    std::vector<Entity> nearTransforms;

    std::set<Entity> nearMaps = gMapSpatialHashTable.GetNear(fromX, fromY, maxDistance);
    std::set<Entity> nearEntities = gEntitiesSpatialHashTable.GetNear(fromX, fromY, maxDistance);
    
    for (const auto& entity : nearEntities) {
        nearTransforms.push_back(entity);
    }
    for (const auto& entity : nearMaps) {
        nearTransforms.push_back(entity);
    }

    return nearTransforms;
}

RayCastResult* LookupPlayerSystem::RayCast(Entity from, float angle) {
    float radians = angle*3.14159/180;
    auto &lookupPlayer = gCoordinator.GetComponent<LookupPlayerComponent>(from);
    auto &transform = gCoordinator.GetComponent<TransformComponent>(from);
    auto &collisionBox = gCoordinator.GetComponent<CollisionBoxComponent>(from);

    float distance = 0;
    float rayDirX = std::cos(radians);
    float rayDirY = std::sin(radians);
    float fromX = transform.x + collisionBox.x + (collisionBox.width / 2);
    float fromY = transform.y + collisionBox.y + (collisionBox.height / 2);

    while (distance < lookupPlayer.distance) {
        distance += 8; // 
        float toX = fromX + rayDirX * distance;
        float toY = fromY + rayDirY * distance;

        SDL_SetRenderDrawColor(gRenderer, 255, 0, 0, 255);
        SDL_RenderLine(gRenderer, gCamera.WorldToScreenX(fromX), gCamera.WorldToScreenY(fromY), gCamera.WorldToScreenX(toX), gCamera.WorldToScreenY(toY));

        std::vector<Entity> nearEntities = GetNearTransforms(toX, toY, 1);

        for (auto entity : nearEntities) {
            if (entity == from) {
                continue;
            }

            auto& otherTransform = gCoordinator.GetComponent<TransformComponent>(entity);
            auto& otherCollisionBox = gCoordinator.GetComponent<CollisionBoxComponent>(entity);

            if (LineBoxCollides(
                fromX, fromY,
                toX, toY,
                 otherTransform.x + otherCollisionBox.x, 
                 otherTransform.y + otherCollisionBox.y, 
                 otherTransform.x + otherCollisionBox.x + otherCollisionBox.width, 
                 otherTransform.y + otherCollisionBox.y + otherCollisionBox.height)) {
                return new RayCastResult{from, entity, distance};
            }
        }
    }

    return NULL;
}




// function self.ray_cast(x, y, angle) 
//     local ray_dir = { x = cos(angle/360), y = sin(angle/360) }
//     local m = ray_dir.y / ray_dir.x 
//     local map_check = { x = flr(x/8), y = flr(y/8) }
//     local ray_unit_step_size = { x = ray_dir.x == 0 and 30000 or abs(1 / ray_dir.x), y = ray_dir.y == 0 and 30000 or abs(1 / ray_dir.y) }
//     local ray_length = { x = 0, y = 0 }
//     local step = { x = 0, y = 0 }

//     if ray_dir.x < 0 then
//       step.x = -1
//       ray_length.x = (x/8 - map_check.x) * ray_unit_step_size.x
//     else 
//       step.x = 1
//       ray_length.x = (map_check.x + 1 - x/8) * ray_unit_step_size.x
//     end

//     if ray_dir.y < 0 then
//       step.y = -1
//       ray_length.y = (y/8 - map_check.y) * ray_unit_step_size.y
//     else 
//       step.y = 1
//       ray_length.y =  (map_check.y + 1 - y/8) * ray_unit_step_size.y
//     end

//     local side = 0
  
//     while true do
//       if ray_length.x < ray_length.y then
//         ray_length.x += ray_unit_step_size.x
//         map_check.x += step.x
//         side = step.x == 1 and 0 or 1
//       else
//         ray_length.y += ray_unit_step_size.y
//         map_check.y += step.y
//         side = step.y == 1 and 2 or 3
//       end

//       -- Check if we hit a wall at the current map cell
//       local f = fget(get_map_tile(map_check.x, map_check.y))

//       if f == FLAGS.Wall or f == FLAGS.Obstacle then
//         -- Calculate the collision point
//         local hit_x, hit_y = 0, 0

//         if side == 0 then --l
//           hit_x, hit_y = map_check.x * 8 - 1, y + (map_check.x * 8 - x -1) * m
//         elseif side == 1 then -- r
//           hit_x, hit_y = map_check.x * 8 + 8, y + (map_check.x * 8 + 8 - x) * m
//         elseif side == 2 then -- d
//           hit_x, hit_y = x + (map_check.y * 8 - y - 1) / m, map_check.y * 8 - 1
//         elseif side == 3 then -- u
//           hit_x, hit_y = x + (map_check.y * 8 + 8 - y) / m, map_check.y * 8 + 8
//         end

//         if line_box_collides(x, y, hit_x, hit_y, ninja.x + 2, ninja.y + 2, ninja.x + 6, ninja.y + 6) and ninja.visible then
//           return hit_x, hit_y, true, true
//         end

//         return hit_x, hit_y, true, false      
//       end
//     end
//   end