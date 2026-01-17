#pragma once
#include <vector>

namespace eng
{
	class Mesh;
	class Material;
	class GraphicsAPI;

	struct RenderCommand
	{
		Mesh* mesh = nullptr;
		Material* material = nullptr;
	};

	class RenderQueue
	{
	public:
		void SubmitCommand(const RenderCommand command);
		void Draw(GraphicsAPI& graphicsAPI);
	private:
		std::vector<RenderCommand> m_commands;
	};
}