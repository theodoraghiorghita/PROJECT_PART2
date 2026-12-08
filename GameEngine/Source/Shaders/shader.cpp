#include "shader.hpp"

void Shader::use()
{
	glUseProgram(id);
}

int Shader::getId()
{
	return id;
}