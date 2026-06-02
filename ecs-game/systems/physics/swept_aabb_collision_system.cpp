#include <iostream>
#include "swept_aabb_collision_system.h"

#include "../../base/coordinator.hpp"
#include "../../components/transform_component.h"
#include "../../components/collision_box_component.h"
#include "../../components/velocity_component.h"
#include "../../data/camera.h"
#include "../../data/collision.h"
#include "../../data/swept_aabb_collision.h"

extern Coordinator gCoordinator;
extern std::vector<SweptAABBCollision> gCollisions;
extern Camera gCamera;

std::shared_ptr<SweptAABBCollisionSystem> SweptAABBCollisionSystem::Init()
{
    Signature collisionSystemSignature;
    collisionSystemSignature.set(gCoordinator.GetComponentType<CollisionBoxComponent>(), true);
    collisionSystemSignature.set(gCoordinator.GetComponentType<TransformComponent>(), true);
    return gCoordinator.RegisterSystem<SweptAABBCollisionSystem>(collisionSystemSignature);
}

SweptAABBCollisionSystem::SweptAABBCollisionSystem()
{
    mCollisionTable.insert({PLAYER, CollisionMask(1 << WALL | 1 << ENEMY | 1 << PROJECTILE | 1 << ITEM)});
    mCollisionTable.insert({WALL, CollisionMask(1 << PLAYER | 1 << ENEMY)});
    mCollisionTable.insert({ENEMY, CollisionMask(1 << PLAYER | 1 << PROJECTILE | 1 << WALL)});
    mCollisionTable.insert({PROJECTILE, CollisionMask(1 << PLAYER | 1 << ENEMY)});
    mCollisionTable.insert({ITEM, CollisionMask(1 << PLAYER)});
    mName = "CollisionSystem";
}

void SweptAABBCollisionSystem::CheckCollision(Entity entity, Entity otherEntity)
{
    
    if (!gCoordinator.HasComponent<VelocityComponent>(entity)) {
        return;
    }
    
    auto& velocity = gCoordinator.GetComponent<VelocityComponent>(entity);
    auto& transform = gCoordinator.GetComponent<TransformComponent>(entity);
    auto& collisionBox = gCoordinator.GetComponent<CollisionBoxComponent>(entity);
    auto& collisionMask = mCollisionTable[collisionBox.tag];

    auto& otherTransform = gCoordinator.GetComponent<TransformComponent>(otherEntity);
    auto& otherCollisionBox = gCoordinator.GetComponent<CollisionBoxComponent>(otherEntity);
    // auto& otherVelocity = gCoordinator.GetComponent<VelocityComponent>(otherEntity);
    auto& otherCollisionMask = mCollisionTable[otherCollisionBox.tag];

    if (!otherCollisionMask.test(collisionBox.tag) && !collisionMask.test(otherCollisionBox.tag))
    {
        return;
    }

    float xInvEntry, yInvEntry; 
    float xInvExit, yInvExit; 

    // find the distance between the objects on the near and far sides for both x and y 
    if (velocity.x > 0.0f) 
    { 
        xInvEntry = otherTransform.x + otherCollisionBox.x - (transform.x + collisionBox.x + collisionBox.width);  
        xInvExit = (otherTransform.x + otherCollisionBox.x + otherCollisionBox.width) - (transform.x + collisionBox.x);
    }
    else 
    { 
        xInvEntry = (otherTransform.x + otherCollisionBox.x + otherCollisionBox.width) - (transform.x + collisionBox.x);  
        xInvExit = otherTransform.x + otherCollisionBox.x - (transform.x + collisionBox.x + collisionBox.width);  
    } 

    if (velocity.y > 0.0f) 
    { 
        yInvEntry = otherTransform.y + otherCollisionBox.y - (transform.y + collisionBox.y + collisionBox.height);  
        yInvExit = (otherTransform.y + otherCollisionBox.y + otherCollisionBox.height) - (transform.y + collisionBox.y);
    }
    else 
    { 
        yInvEntry = (otherTransform.y + otherCollisionBox.y + otherCollisionBox.height) - (transform.y + collisionBox.y);  
        yInvExit = otherTransform.y + otherCollisionBox.y - (transform.y + collisionBox.y + collisionBox.height);  
    }

    float xEntry, yEntry; 
    float xExit, yExit; 

    if (velocity.x == 0.0f) 
    { 
        xEntry = -std::numeric_limits<float>::infinity(); 
        xExit = std::numeric_limits<float>::infinity(); 
    } 
    else 
    { 
        xEntry = xInvEntry / velocity.x; 
        xExit = xInvExit / velocity.x; 
    } 

    if (velocity.y == 0.0f) 
    { 
        yEntry = -std::numeric_limits<float>::infinity(); 
        yExit = std::numeric_limits<float>::infinity(); 
    } 
    else 
    { 
        yEntry = yInvEntry / velocity.y; 
        yExit = yInvExit / velocity.y; 
    }

    float entryTime = std::max(xEntry, yEntry); 
    float exitTime = std::min(xExit, yExit);

    int normalX = 0;
    int normalY = 0;

    if (entryTime > exitTime || xEntry < 0.0f && yEntry < 0.0f || xEntry > 1.0f || yEntry > 1.0f) { 
        // normalX = 0.0f; 
        // normalY = 0.0f; 
        return;
    } else {  // if there was a collision 
      // calculate normal of collided surface
      if (xEntry > yEntry) { 
            if (xInvEntry < 0.0f) { 
                normalX = 1; 
                normalY = 0; 
            } else { 
                normalX = -1; 
                normalY = 0;
            } 
      } else  { 
            if (yInvEntry < 0.0f) { 
                normalX = 0; 
                normalY = 1; 
            } else { 
                normalX = 0; 
                normalY = -1; 
            } 
      } // return the time of collisionreturn entryTime; 

      gCollisions.push_back({ entity, otherEntity, entryTime, normalX, normalY });

    //   float dotprod = (velocity.x * normalY + velocity.y * normalX) * remainingtime; 
        // NewBox.vx = dotprod * normaly; NewBox.vy = dotprod * normalx;

    }
    
}



void SweptAABBCollisionSystem::_Update(float deltaTime)
{
    std::set<Entity> checked;

    for (auto entity : mEntities)
    {
        if (checked.find(entity) != checked.end()) continue;

        for (auto otherEntity : mEntities) {
            if (entity == otherEntity) continue;
            if (checked.find(otherEntity) != checked.end()) continue;
        
            checked.insert(otherEntity);
            CheckCollision(entity, otherEntity);
        }

        checked.insert(entity);
    }
}