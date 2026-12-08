#pragma once

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>

#include "vertex.hpp"

#include "../Shaders/shader.hpp"
#include "../Texture/texture.hpp"

class Mesh
{
	private:
		void deleteResources();
		void initResources(bool includeTextures);
		void resetResources(bool includeTextures);

	public:
		std::vector<Vertex> vertices;
		std::vector<int> indices;
		std::vector<Texture> textures;

		unsigned int vao = 0, vbo = 0, ibo = 0;

		Mesh(std::vector<Vertex> vertices, std::vector<int> indices, std::vector<Texture> textures) :
			vertices(vertices),
			indices(indices),
			textures(textures)
		{
			resetResources(true);
		};
		Mesh(std::vector<Vertex> vertices, std::vector<int> indices) :
			vertices(vertices),
			indices(indices)
		{
			resetResources(false);
		};
		~Mesh()
		{
			deleteResources();
		};

		Mesh(const Mesh&) = delete;
		Mesh& operator=(const Mesh&) = delete;
		Mesh(Mesh&& other) noexcept;
		Mesh& operator=(Mesh&& other) noexcept;

		void setTextures(std::vector<Texture> textures);
		void draw(Shader shader);
};