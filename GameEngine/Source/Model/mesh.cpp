#include "mesh.hpp"
#include <utility>

Mesh::Mesh(Mesh&& other) noexcept
	: vertices(std::move(other.vertices)),
	  indices(std::move(other.indices)),
	  textures(std::move(other.textures)),
	  vao(other.vao),
	  vbo(other.vbo),
	  ibo(other.ibo)
{
	other.vao = 0;
	other.vbo = 0;
	other.ibo = 0;
}

Mesh& Mesh::operator=(Mesh&& other) noexcept
{
	if (this == &other)
		return *this;

	deleteResources();

	vertices = std::move(other.vertices);
	indices = std::move(other.indices);
	textures = std::move(other.textures);
	vao = other.vao;
	vbo = other.vbo;
	ibo = other.ibo;

	other.vao = 0;
	other.vbo = 0;
	other.ibo = 0;

	return *this;
}

void Mesh::draw(Shader shader)
{
	unsigned int diffuseNr = 1;
	unsigned int specularNr = 1;
	unsigned int normalNr = 1;
	unsigned int heightNr = 1;

	for (unsigned int i = 0; i < textures.size(); i++)
	{
		glActiveTexture(GL_TEXTURE0 + i); 
											
		std::string number;
		std::string name = textures[i].type;

		if (name == "texture_diffuse")
		{
			number = std::to_string(diffuseNr++);
		}
		else if (name == "texture_specular")
		{
			number = std::to_string(specularNr++);
		}
		else if (name == "texture_normal")
		{
			number = std::to_string(normalNr++);
		}
		else if (name == "texture_height")
		{
			number = std::to_string(heightNr++);
		}

		glUniform1i(glGetUniformLocation(shader.getId(), (name + number).c_str()), i);
		glBindTexture(GL_TEXTURE_2D, textures[i].id);
	}

	glBindVertexArray(vao);
	glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
	glBindVertexArray(0);

	glActiveTexture(GL_TEXTURE0);
}

void Mesh::deleteResources()
{
	if (vao != 0)
		glDeleteVertexArrays(1, &vao);
	if (vbo != 0)
		glDeleteBuffers(1, &vbo);
	if (ibo != 0)
		glDeleteBuffers(1, &ibo);

	vao = 0;
	vbo = 0;
	ibo = 0;
}

void Mesh::initResources(bool includeTextures)
{
	glGenVertexArrays(1, &vao);
	glGenBuffers(1, &vbo);
	glGenBuffers(1, &ibo);

	glBindVertexArray(vao);
	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), &vertices[0], GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), &indices[0], GL_STATIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);

	if (includeTextures)
	{
		glEnableVertexAttribArray(1);
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normals));

		glEnableVertexAttribArray(2);
		glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, textureCoords));
	}

	glBindVertexArray(0);
}

void Mesh::resetResources(bool includeTextures)
{
	deleteResources();
	initResources(includeTextures);
}

void Mesh::setTextures(std::vector<Texture> textures)
{
	this->textures = textures;
	resetResources(true);
}