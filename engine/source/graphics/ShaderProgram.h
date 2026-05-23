#pragma once
#include <string>
#include <unordered_map>
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/mat4x4.hpp>
#include <vector>

namespace eng
{
	class Texture;

	class ShaderProgram
	{
	public:
		ShaderProgram() = delete;
		ShaderProgram(const ShaderProgram &) = delete;
		ShaderProgram &operator=(const ShaderProgram &) = delete;
		explicit ShaderProgram(GLint shaderProgramId);
		~ShaderProgram();

		void Bind();
		GLint GetUniformLocation(const std::string &name);
		void SetUniform(const std::string &name, float value);
		void SetUniform(const std::string &name, float v0, float v1);
		void SetUniform(const std::string &name, glm::mat4 &mat);
		void SetUniform(const std::string &name, const glm::vec3 &value);
		void SetUniform(const std::string &name, const std::vector<glm::mat4> &mats);
		void SetTexture(const std::string &name, Texture *texture);

	private:
		std::unordered_map<std::string, GLint> m_uniformLocationCache;
		GLuint m_shaderProgramId = 0;
		int m_currentTextureUnit = 0;
	};
}