#pragma once
#include <string>
#include <vector>
#include <memory>
#include <glm/glm.hpp>
#include <glm/mat4x4.hpp>

namespace eng
{
	class GameObject
	{
	public:
		virtual ~GameObject() = default;
		virtual void Update(float deltaTime);
		const std::string& GetName() const;
		void SetName(const std::string& name);
		GameObject* GetParent();

		bool IsAlive() const;
		void SetIsAlive(bool isAlive);
		void MarkForDestroy();

		const glm::vec3 GetPosition() const;
		void SetPosition(const glm::vec3 position);

		const glm::vec3 GetRotation() const;
		void SetRotation(const glm::vec3 rotation);

		const glm::vec3 GetScale() const;
		void SetScale(const glm::vec3 scale);

		glm::mat4 GetLocalTransform() const;
		glm::mat4 GetWorldTransform() const;


	protected:
		GameObject() = default;

	private:
		std::string m_name;
		GameObject* m_parent = nullptr;
		std::vector<std::unique_ptr<GameObject>> m_children;
		bool isAlive = true;

		glm::vec3 m_position = glm::vec3(0.0f);
		glm::vec3 m_rotation = glm::vec3(0.0f);
		glm::vec3 m_scale = glm::vec3(0.5f);

		friend class Scene;
	};
}