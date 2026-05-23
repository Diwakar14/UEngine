#include <render/RenderQueue.h>
#include "graphics/GraphicsAPI.h"
#include "render/Mesh.h"
#include "render/Material.h"
#include "graphics/ShaderProgram.h"

namespace eng
{
	void RenderQueue::SubmitCommand(const RenderCommand command)
	{
		m_commands.push_back(command);
	}

	void RenderQueue::Draw(GraphicsAPI& graphicsAPI, CameraData& cameraData, const std::vector<LightData>& lights)
	{
		for(auto& command : m_commands)
		{
			graphicsAPI.BindMaterial(command.material);
			auto shaderProgram = command.material->GetShaderProgram();

			shaderProgram->SetUniform("uModel", command.modelMatrix);
			shaderProgram->SetUniform("uView", cameraData.viewMatrix);
			shaderProgram->SetUniform("uProjection", cameraData.projectionMatrix);
			shaderProgram->SetUniform("uCameraPos", cameraData.position);

			if (!lights.empty())
			{
				auto& light = lights[0];
				shaderProgram->SetUniform("uLight.color", light.color);
				shaderProgram->SetUniform("uLight.position", light.position);
			}

			// Upload bone matrices if present
			if (!command.bones.empty())
			{
				shaderProgram->SetUniform("uBones", command.bones);
			}

			graphicsAPI.BindMesh(command.mesh);
			graphicsAPI.DrawMesh(command.mesh);
		}

		m_commands.clear();
	}
}