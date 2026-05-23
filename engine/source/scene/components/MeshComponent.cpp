#include "scene/components/MeshComponent.h"
#include "render/Material.h"
#include "render/Mesh.h"
#include "render/RenderQueue.h"
#include "scene/GameObject.h"
#include "UEngine.h"
#include "scene/components/SkinComponent.h"

namespace eng
{
	MeshComponent::MeshComponent(const std::shared_ptr<Material> &material, const std::shared_ptr<Mesh> &mesh)
		: m_material(material), m_mesh(mesh)
	{
	}

	void MeshComponent::Update(float deltaTime)
	{
		if (!m_material || !m_mesh)
			return;

		eng::RenderCommand command;
		command.material = m_material.get();
		command.mesh = m_mesh.get();
		command.modelMatrix = GetOwner()->GetWorldTransform();

		// If there's a skin component attached we forward bone matrices
		if (auto skin = GetOwner()->GetComponent<SkinComponent>())
		{
			// Ensure fresh matrices (GetJointMatrices recomputes)
			command.bones = skin->GetJointMatrices();
		}

		auto &renderQueue = eng::Engine::GetInstance().GetRenderQueue();
		renderQueue.SubmitCommand(command);
	};
}