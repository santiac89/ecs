#include <iostream>
#include "velocity_system.h"

#include "../../base/coordinator.hpp"
#include "../../components/transform_component.h"
#include "../../components/collision_box_component.h"
#include "../../components/velocity_component.h"
#include "../../data/collision.h"

extern Coordinator gCoordinator;
extern std::vector<Collision> gCollisions;

std::shared_ptr<VelocitySystem> VelocitySystem::Init()
{
    Signature velocitySystemSignature;
    velocitySystemSignature.set(gCoordinator.GetComponentType<VelocityComponent>(), true);
    velocitySystemSignature.set(gCoordinator.GetComponentType<TransformComponent>(), true);
    return gCoordinator.RegisterSystem<VelocitySystem>(velocitySystemSignature);
}

VelocitySystem::VelocitySystem()
{
    mName = "VelocitySystem";
}

int Sign(float number) {
    return (number > 0) ? 1 : ((number < 0) ? -1 : 0);
}

void VelocitySystem::_Update(float deltaTime)
{
    for (auto entity : mEntities)
    {
        auto& velocity = gCoordinator.GetComponent<VelocityComponent>(entity);
        auto& transform = gCoordinator.GetComponent<TransformComponent>(entity);

        transform.xReminder += velocity.x * deltaTime;
        transform.yReminder += velocity.y * deltaTime;

        float moveX = round(transform.xReminder);
        float moveY = round(transform.yReminder);

        if (moveX != 0) { 
            transform.xReminder -= moveX; 
            int sign = Sign(moveX); 

            while (moveX != 0) 
            { 
                transform.x += sign; 
                moveX -= sign; 
            } 
        } 

        if (moveY != 0) { 
            transform.yReminder -= moveY; 
            int sign = Sign(moveY); 

            while (moveY != 0) 
            { 
                transform.y += sign; 
                moveY -= sign; 
            } 
        } 

    }
}
