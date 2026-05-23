#pragma once
#include <vector>
#include <glm/mat4x4.hpp>

#include "Common.h"

namespace eng
{
	class Mesh;
	class Material;
	class GraphicsAPI;

	struct RenderCommand
	{
		Mesh *mesh = nullptr;
		Material *material = nullptr;
		glm::mat4 modelMatrix;
		std::vector<glm::mat4> bones;
	};

	class RenderQueue
	{
	public:
		void SubmitCommand(const RenderCommand command);
		void Draw(GraphicsAPI &graphicsAPI, CameraData &cameraData, const std::vector<LightData> &lights);

	private:
		std::vector<RenderCommand> m_commands;
	};
}