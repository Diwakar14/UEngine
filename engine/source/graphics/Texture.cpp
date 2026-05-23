#include "graphics/Texture.h"
#include "UEngine.h"

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

namespace eng
{
	Texture::Texture(int width, int height, int channels, unsigned char* data) 
		:m_width(width),m_height(height), m_channels(channels)
	{
		Init(width, height, channels, data);
	}

	Texture::~Texture() 
	{
		if (m_textureID > 0)
		{
			glDeleteTextures(1, &m_textureID);
		}
	}

	void Texture::Init(int width, int height, int channels, unsigned char* data)
	{

		const char* ch = (char*)data;
		if (strlen(ch) == 0)
		{
			return;
		}

		glGenTextures(1, &m_textureID);
		glBindTexture(GL_TEXTURE_2D, m_textureID);

		GLuint internalFormat = GL_RGB;
		GLenum format = GL_RGB;

		if (m_channels == 4)
		{
			internalFormat = GL_RGBA;
			format = GL_RGBA;
		}

		glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, m_width, m_height, 0, format, GL_UNSIGNED_BYTE, data);

		glGenerateMipmap(GL_TEXTURE_2D);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	}

	std::shared_ptr<Texture> Texture::Load(const std::string& path)
	{
		int width, height, channels;

		auto& fs = eng::Engine::GetInstance().GetFileSystem();
		auto fullPath = fs.GetAssetsFolder() / path;

		if (!std::filesystem::exists(fullPath))
		{
			return nullptr;
		}

		std::shared_ptr<Texture> texture;
		unsigned char* data = stbi_load(fullPath.string().c_str(), &width, &height, &channels, 0);
		if (data)
		{
			texture = std::make_shared<eng::Texture>(width, height, channels, data);
			stbi_image_free(data);
		}

		return texture;
	}
	GLuint Texture::GetID() const
	{
		return m_textureID;
	}


	std::shared_ptr<Texture> TextureManager::GetOrLoadTexture(const std::string& path)
	{
		auto it = m_textureManager.find(path);
		if (it != m_textureManager.end())
		{
			return it->second;
		}

		auto texture = Texture::Load(path);
		m_textureManager[path] = texture;
		return texture;
	}
}