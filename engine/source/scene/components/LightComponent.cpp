#include "scene/components/LightComponent.h"

namespace eng
{
	void LightComponent::Update(float deltaTime)
	{

	}

	const glm::vec3& LightComponent::GetColor()
	{
		return m_color;
	}

	void LightComponent::SetColor(const glm::vec3& color)
	{
		m_color = color;
	}
}