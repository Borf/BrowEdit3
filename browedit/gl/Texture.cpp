#include <Windows.h> //for warning
#include <glad/gl.h>
#include "Texture.h"

#include <browedit/util/FileIO.h>
#include <browedit/util/Util.h>
#include <iostream>
#include <stb/stb_image.h>

namespace gl
{
	Texture::Texture() {
	}

	Texture::Texture(const std::string& fileName, bool flipSelection, bool powerOfTwo) : fileName(fileName), flipSelection(flipSelection), powerOfTwo(powerOfTwo)
	{
		ids = nullptr;
		if (fileName.size() >= 4) {
			std::string ext = fileName.substr(fileName.size() - 4);

			if (_stricmp(ext.c_str(), ".tga") == 0)
				semiTransparent = true;
			if (_stricmp(ext.c_str(), ".gif") != 0)
				reload();
		}
	}

	Texture::Texture(int width, int height) : width(width), height(height), fileName("")
	{
		ids = new GLuint[1];
		glGenTextures(1, &ids[0]);
		glBindTexture(GL_TEXTURE_2D, ids[0]);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		loaded = true;
	}

	Texture::~Texture()
	{
		if (ids)
		{
			glDeleteTextures(frameCount, ids);
			delete[] ids;
		}
	}

	void Texture::reload()
	{
		if (fileName == "")
			return;
		tryLoaded = true;
		int comp;
		stbi_set_flip_vertically_on_load(flipSelection);

		std::istream* is = util::FileIO::open(fileName);
		if (!is)
		{
			std::cerr << "Texture: Could not open " << fileName << std::endl;
			ids = nullptr;
			return;
		}
		is->seekg(0, std::ios_base::end);
		std::size_t len = is->tellg();
		if (len <= 0 || len > 100 * 1024 * 1024)
		{
			std::cerr << "Texture: Error opening texture " << fileName << ", file is either empty or too large"<<std::endl;
			delete is;
			return;
		}
		char* buffer = new char[len];
		is->seekg(0, std::ios_base::beg);
		is->read(buffer, len);
		delete is;

		if (fileName.substr(fileName.size() - 4) == ".gif")
		{
			int* delays;
			auto data = stbi_load_gif_from_memory((stbi_uc*)buffer, (int)len, &delays, &width, &height, &frameCount, &comp, 4);
			if (ids == nullptr)
			{
				ids = new GLuint[frameCount];
				glGenTextures(frameCount, ids);
			}
			for(int frame = 0; frame < frameCount; frame++)
			{
				glBindTexture(GL_TEXTURE_2D, ids[frame]);
				glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data+(width*height*4)*frame);
				glGenerateMipmap(GL_TEXTURE_2D);
				glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, defaultEnableMipmap ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
				glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
				glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
				glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
			}
			stbi_image_free(data);
		}
		else
		{
			unsigned char* data = stbi_load_from_memory((stbi_uc*)buffer, (int)len, &width, &height, &comp, 4);
			if (!data)
			{
				std::cerr << "Texture: " << fileName << " could not load; error: " << stbi_failure_reason() << std::endl;
				return;
			}

			reload(data, GL_RGBA);
			stbi_image_free(data);
		}

		loaded = true;
	}

	void Texture::reload(unsigned char* data, GLint pixelFormat) {
		util::imageDitherAndPinkRemove(fileName, data, width, height);

		int imWidth = width;
		int imHeight = height;
		bool freeData = false;

		if (powerOfTwo) {
			// Get power-of-two dimensions.
			textureWidth = 1;
			while (textureWidth < imWidth)
				textureWidth <<= 1;

			textureHeight = 1;
			while (textureHeight < imHeight)
				textureHeight <<= 1;

			if (textureWidth != imWidth || textureHeight != imHeight)
			{
				unsigned char* padded = new unsigned char[textureWidth * textureHeight * 4]();

				for (int y = 0; y < imHeight; ++y)
				{
					memcpy(padded + y * textureWidth * 4, data + y * imWidth * 4, imWidth * 4);
				}

				data = padded;
				freeData = true;
				imWidth = textureWidth;
				imHeight = textureHeight;
			}
		}
		else {
			textureWidth = imWidth;
			textureHeight = imHeight;
		}

		if (ids == nullptr)
		{
			frameCount = 1;
			ids = new GLuint[1];
			glGenTextures(frameCount, ids);
		}
		glBindTexture(GL_TEXTURE_2D, ids[0]);
		glTexImage2D(GL_TEXTURE_2D, 0, pixelFormat, imWidth, imHeight, 0, pixelFormat, GL_UNSIGNED_BYTE, data);
		//std::cout << "Texture: loaded " << fileName << std::endl;;
		glGenerateMipmap(GL_TEXTURE_2D);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, defaultEnableMipmap ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		// RSM2 animated textures use GL_REPEAT
		// Default textures use GL_CLAMP_TO_EDGE
		// So either option defined is incorrect, but it's easier to just use GL_REPEAT. Normally, textures don't get past the [0..1] range.
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

		if (freeData)
			delete[] data;

		tryLoaded = true;
	}

	void Texture::setWrapMode(GLuint mode)
	{
		bind();
		glTexParameteri(textureArray ? GL_TEXTURE_2D_ARRAY : GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, mode);
		glTexParameteri(textureArray ? GL_TEXTURE_2D_ARRAY : GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, mode);
	}

	void Texture::setMipmap(bool value)
	{
		bind();
		glTexParameteri(textureArray ? GL_TEXTURE_2D_ARRAY : GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, value ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
	}

	GLuint Texture::getId(int index)
	{
		if (!tryLoaded)
			reload();

		return ids[index];
	}

	void Texture::setSubImage(char* data, int x, int y, int width, int height)
	{
		if (textureArray)
			return;

		bind();
		glTexSubImage2D(GL_TEXTURE_2D, 0, x, y, width, height, GL_RGBA, GL_UNSIGNED_BYTE, data);
	}
	void Texture::resize(int width, int height)
	{
		if (textureArray)
			return;

		bind();
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
	}

	GLuint Texture::getAnimatedTextureId()
	{
		if (!tryLoaded)
			reload();
		if (loaded)
			return ids[(int)(glfwGetTime() * 10) % frameCount];
		else
			return 0;
	}

	void Texture::bind()
	{
		if (!tryLoaded)
			reload();
		if (loaded)
		{
			if (textureArray)
				glBindTexture(GL_TEXTURE_2D_ARRAY, ids[0]);
			else if (frameCount > 1)
				glBindTexture(GL_TEXTURE_2D, ids[(int)(glfwGetTime() * 10) % frameCount]);
			else
				glBindTexture(GL_TEXTURE_2D, ids[0]);
		}
	}

	TexturePoT::TexturePoT() : Texture()
	{
		powerOfTwo = true;
	}

	TexturePoT::TexturePoT(const std::string& fileName, bool flipSelection) : Texture(fileName, flipSelection, true)
	{
	}

	TexturePoT::TexturePoT(int width, int height) : Texture(width, height)
	{
		powerOfTwo = true;
	}

	TextureArray::TextureArray(int width, int height, int depth) : Texture()
	{
		ids = new GLuint[1];
		glGenTextures(1, &ids[0]);
		glBindTexture(GL_TEXTURE_2D_ARRAY, ids[0]);
		glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL_RGBA, width, height, depth, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);

		glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		textureArray = true;
		loaded = true;
	}

	void TextureArray::setSubImage(char* data, int x, int y, int z, int width, int height)
	{
		bind();
		glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, x, y, z, width, height, 1, GL_RGBA, GL_UNSIGNED_BYTE, data);
	}
}