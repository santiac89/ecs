#pragma once


#include "entity_manager.h"
#include "component_manager.hpp"
#include "system_manager.hpp"
#include "entity.h"
#include "signature.h"
#include "component_type.h"
#include <memory>
#include <vector>

class Coordinator
{
public:
	void Init()
	{
		// Create pointers to each manager
		mComponentManager = std::make_unique<ComponentManager>();
		mEntityManager = std::make_unique<EntityManager>();
		mSystemManager = std::make_unique<SystemManager>();
    mDestroyedEntities = std::vector<Entity>();
	}

	Entity CreateEntity()
	{
		return mEntityManager->CreateEntity();
	}

	void DestroyEntity(Entity entity)
	{
		mEntityManager->DestroyEntity(entity);
		mComponentManager->EntityDestroyed(entity);
		mSystemManager->EntityDestroyed(entity);
	}

  void DeferDestroyEntity(Entity entity) {
    if (std::find(mDestroyedEntities.begin(), mDestroyedEntities.end(), entity) == mDestroyedEntities.end()) {
      mDestroyedEntities.push_back(entity);
    }
  }

  void CleanUp() {
    for (Entity entity : mDestroyedEntities) {
       DestroyEntity(entity);
    }
    mDestroyedEntities.clear();
  }

	template<typename T>
	void RegisterComponent()
	{
		mComponentManager->RegisterComponent<T>();
	}

	template<typename T>
	void AddComponent(Entity entity, T component)
	{
		mComponentManager->AddComponent<T>(entity, component);

		auto signature = mEntityManager->GetSignature(entity);
		signature.set(mComponentManager->GetComponentType<T>(), true);
		mEntityManager->SetSignature(entity, signature);

		mSystemManager->EntitySignatureChanged(entity, signature);
	}

	template<typename T>
	void RemoveComponent(Entity entity)
	{
		mComponentManager->RemoveComponent<T>(entity);

		auto signature = mEntityManager->GetSignature(entity);
		signature.set(mComponentManager->GetComponentType<T>(), false);
		mEntityManager->SetSignature(entity, signature);

		mSystemManager->EntitySignatureChanged(entity, signature);
	}

	template<typename T>
	void ReplaceComponent(Entity entity, T component) {
		mComponentManager->RemoveComponent<T>(entity);
		mComponentManager->AddComponent<T>(entity, component);
	}

	template<typename T>
	T& GetComponent(Entity entity)
	{
		return mComponentManager->GetComponent<T>(entity);
	}

	template<typename T>
	bool HasComponent(Entity entity)
	{
		return mComponentManager->HasComponent<T>(entity);
	}

	template<typename T>
	ComponentType GetComponentType()
	{
		return mComponentManager->GetComponentType<T>();
	}

	template<typename T>
	std::shared_ptr<T> RegisterSystem(Signature signature)
	{
		return mSystemManager->RegisterSystem<T>(signature);
	}

	template<typename T>
	std::shared_ptr<T> RegisterSystem(std::shared_ptr<T> system, Signature signature)
	{
		return mSystemManager->RegisterSystem<T>(system, signature);
	}

	// template<typename T>
	// void SetSystemSignature(Signature signature)
	// {
	// 	mSystemManager->SetSignature<T>(signature);
	// }


private:
	std::unique_ptr<ComponentManager> mComponentManager;
	std::unique_ptr<EntityManager> mEntityManager;
	std::unique_ptr<SystemManager> mSystemManager;
  std::vector<Entity> mDestroyedEntities;
};
