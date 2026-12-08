#pragma once

#include <glew/glew.h>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

#include "shaderLoader.hpp"

class Shader
{
	private:
		std::string vertexShaderFilePath;
		std::string fragmentShaderFilePath;

		unsigned int id;

	public:
		Shader(const char* vertexShaderFilePath, const char* fragmentShaderFilePath) :
			vertexShaderFilePath(vertexShaderFilePath),
			fragmentShaderFilePath(fragmentShaderFilePath)
		{
			id = LoadShaders(vertexShaderFilePath, fragmentShaderFilePath);
		};
		~Shader() {};

		void use();
		int getId();
};