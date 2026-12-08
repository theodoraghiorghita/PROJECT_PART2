#pragma once

#include <cerrno>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <algorithm>
#include <cctype>
#include <string>
#include <vector>

#include "textureLoader.hpp"

// Global variables
#include "../Globals/globals.hpp"

namespace ImageUtils
{
	struct ImageData
	{
		std::vector<unsigned char> data;
		unsigned int width = 0;
		unsigned int height = 0;
		unsigned int imageSize = 0;
		std::string format = "UNKNOWN";
	};

	void gracefulExit()
	{
		if (window.getWindow())
		{
			glfwHideWindow(window.getWindow());
		}
		(void)getchar();
		std::exit(EXIT_FAILURE);
	}

	namespace ImageLoadingUtils
	{
		ImageData* loadBMP(const char* imageFilePath)
		{
			const unsigned int bmpHeaderSize = 54;
			unsigned char header[bmpHeaderSize];
			unsigned int dataPos;
			unsigned int imageSize;
			unsigned int width, height;

			std::FILE* file = std::fopen(imageFilePath, "rb");
			if (!file)
			{
				std::cerr << imageFilePath << " could not be opened: " << std::strerror(errno) << ".\n";
				ImageUtils::gracefulExit();
			}

			if (std::fread(header, 1, bmpHeaderSize, file) != bmpHeaderSize)
			{
				std::cerr << "Not a correct BMP file.\n";
				ImageUtils::gracefulExit();
			}

			if (header[0] != 'B' || header[1] != 'M' ||
				*(int*)&(header[0x1C]) != 24 || *(int*)&(header[0x1E]) != 0)
			{
				std::cerr << "Not a correct BMP file.\n";
				ImageUtils::gracefulExit();
			}

			dataPos = *(int*)&(header[0x0A]);
			imageSize = *(int*)&(header[0x22]);
			width = *(int*)&(header[0x12]);
			height = *(int*)&(header[0x16]);

			if (imageSize == 0)
			{
				imageSize = width * height * 3;
			}
			if (dataPos == 0)
			{
				dataPos = 54;
			}

			ImageData* imageData = new ImageData;
			imageData->data.resize(imageSize);
			std::fread(imageData->data.data(), 1, imageSize, file);
			std::fclose(file);

			imageData->width = width;
			imageData->height = height;
			imageData->imageSize = imageSize;
			imageData->format = "BMP";

			return imageData;
		}
	}

	constexpr unsigned int str2intHasher(const char* str, int h = 0)
	{
		// Some random function to hash strings to integers at compile time for switch-case statements
		return !str[h] ? 5381 : (str2intHasher(str, h + 1) * 33) ^ str[h];
	}

	ImageData* loadImageData(const char* imageFilePath)
	{
		const char* imageFormat = nullptr;
		size_t dotPosition = std::string(imageFilePath).find_last_of('.');
		if (dotPosition != std::string::npos)
		{
			imageFormat = imageFilePath + dotPosition + 1;
		}
		else
		{
			std::cerr << "Cannot determine the image format for file: " << imageFilePath << ".\n";
			ImageUtils::gracefulExit();
		}

		std::cout << "Reading image from: " << imageFilePath << ".\n";

		switch (str2intHasher(imageFormat))
		{
			case str2intHasher("bmp"):
			case str2intHasher("BMP"):
				return ImageLoadingUtils::loadBMP(imageFilePath);
				break;
			default:
				std::cerr << "Unsupported image format: " << imageFormat << "!\n";
				std::cerr << "Implement your own parsing function for it!\n";
				ImageUtils::gracefulExit();
				break;
		}

		return nullptr;
	}

	GLuint createOpenGLTexture(ImageData* imageData)
	{
		GLuint textureID;
		glGenTextures(1, &textureID);

		glBindTexture(GL_TEXTURE_2D, textureID);
		glTexImage2D(GL_TEXTURE_2D,
			0, GL_RGB, imageData->width, imageData->height, 0,
			GL_BGR, GL_UNSIGNED_BYTE, imageData->data.data());

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

		glGenerateMipmap(GL_TEXTURE_2D);

		delete imageData;

		return textureID;
	}
}

[[nodiscard]]
GLuint LoadTexture(const char* imageFilePath)
{
	// Parse image file into an intermediary ImageData structure
	ImageUtils::ImageData* imageData = ImageUtils::loadImageData(imageFilePath);

	// Create OpenGL texture from abovementioned structure
	GLuint textureID = ImageUtils::createOpenGLTexture(imageData);

	return textureID;
}