#pragma once
#include "scene/Component.h"
#include "physics/KinematicCharacterController.h"

namespace eng
{
	class PlayerControllerComponent : public Component
	{
		COMPONENT(PlayerControllerComponent);
	public:
		void Init() override;
		void Update(float deltaTime) override;

	private:
		float m_sensitivity = 3.0f;
		float m_moveSpeed = 20.0f;
		float m_xRot = 0.0f;
		float m_yRot = 0.0f;

		std::unique_ptr<KinematicCharacterController> m_kinematicCharacterController;
	};
}