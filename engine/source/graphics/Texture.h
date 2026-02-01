#pragma once
#include <GL/glew.h>
#include <memory>
#include <string>
#include <unordered_map>

namespace eng
{
	class Texture
	{
	public:
		Texture(int width, int height, int channels, unsigned char* data);
		~Texture();

		void Init(int width, int height, int channels, unsigned char* data);

		static std::shared_ptr<Texture> Load(const std::string& path);

		GLuint GetID() const;

	private:
		int m_width = 0;
		int m_height = 0;
		int m_channels = 0;
		GLuint m_textureID = 0;
	};

	class TextureManager
	{
	public:
		std::shared_ptr<Texture> GetOrLoadTexture(const std::string& path);
	private:
		std::unordered_map<std::string, std::shared_ptr<Texture>> m_textureManager;
	};
}