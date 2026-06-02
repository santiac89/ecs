#pragma once

#include <set>
#include "entity.h"
#include <chrono>
#include <iostream>
#include "../data/camera.h"

class System
{
	private:
		virtual void _Update(float deltaTime) = 0;
	protected:
		std::string mName;
		bool mDebug = false;
	public:
		void Update(float deltaTime) {
			auto now = std::chrono::high_resolution_clock::now();
			_Update(deltaTime);
			auto end = std::chrono::high_resolution_clock::now();
			auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - now);
			if (mDebug) {
				std::cout << mName << " Entities: " << mEntities.size() << " Time: " << duration.count() << "ms" << std::endl;
			}
		}
		std::set<Entity> mEntities;
};