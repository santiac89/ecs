#pragma once
#include <vector>
#include "../base/system.h"

class SystemsCoordinator {

    private:
        std::vector<std::shared_ptr<System>> mRenderSystems;
        std::vector<std::shared_ptr<System>> mPhysicsSystems;
        void RegisterFixedUpdateSystems();
        void RegisterUpdateSystems();

    public:
        SystemsCoordinator();
        void Init();
        void RenderUpdate(float dt);
        void PhysicsUpdate(float dt);

};