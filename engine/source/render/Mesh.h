#pragma once
#include "graphics/VertexLayout.h"


namespace eng
{
	class Mesh
	{
	public:
		Mesh(const VertexLayout& layout, const std::vector<float>& vertices, const std::vector<uint32_t>& indices);
		Mesh(const VertexLayout& layout, const std::vector<float>& vertices);
		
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