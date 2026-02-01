#pragma once
#include "scene/Component.h"
#include <glm/vec3.hpp>


namespace eng
{
	class LightComponent : public Component
	{
		COMPONENT(LightComponent);
	public:
		void Update(float deltaTime) override;
		const glm::vec3& GetColor();
		void SetColor(const glm::vec3& color);

	private:
		glm::vec3 m_color = glm::vec3(1.0f);
	};
}