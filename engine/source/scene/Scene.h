#pragma once
#include "scene/GameObject.h"
#include "Common.h"

#include <vector>
#include <string>
#include <memory>

namespace eng
{

	class Scene
	{
	public:
		void Update(float delta);
		void Clear();

		GameObject* CreateObject(const std::string& name, GameObject* parent = nullptr);

		template<typename T, typename = typename std::enable_if_t<std::is_base_of_v<GameObject, T>>>
		T* CreateObject(const std::string& name, GameObject* parent = nullptr)
		{
			auto obj = new T();
			obj->SetName(name);
			obj->m_scene = this;
			SetParent(obj, parent);
			return obj;
		}

		bool SetParent(GameObject* object, GameObject* parent);
		void SetMainCamera(GameObject* object);
		GameObject* GetMainCamera();
		std::vector<LightData> CollectLights();

	private:
		void CollectLightRecursive(GameObject* obj, std::vector<LightData>& out);
	private:
		std::vector <std::unique_ptr<GameObject>> m_objects;
		GameObject* m_mainCamera = nullptr;
	};
}