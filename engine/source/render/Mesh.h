#pragma once
#include "graphics/VertexLayout.h"
#include <memory>
#include <string>
#include <glm/vec3.hpp>

namespace eng
{
	class Mesh
	{
	public:
		Mesh(const VertexLayout& layout, const std::vector<float>& vertices, const std::vector<uint32_t>& indices);
		Mesh(const VertexLayout& layout, const std::vector<float>& vertices);
		
		static std::shared_ptr<Mesh> CreateBox(const glm::vec3& extents = glm::vec3(1.0f));
		//static std::shared_ptr<Mesh> Load(const std::string& path);

		void Draw();
		void Bind();

	private:
		GLuint m_VBO = 0;  // Vertex Buffer Object
		GLuint m_EBO = 0;  // Element Buffer Object (Index Buffer)
		GLuint m_VAO = 0;  // Vertex Array Object

		VertexLayout m_vertexLayout;
		size_t m_vertexCount = 0;
		size_t m_indexCount = 0;
	};
}