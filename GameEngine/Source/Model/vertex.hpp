#pragma once
#include <glm/glm.hpp>

struct Vertex
{
	glm::vec3 pos{ 0.0f };
	glm::vec3 normals{ 0.0f };
	glm::vec2 textureCoords{ 0.0f };

	Vertex() = default;

	Vertex(const glm::vec3& position) :
		pos(position)
	{};

	Vertex(const glm::vec3& position, const glm::vec3& normal) :
		pos(position),
		normals(normal)
	{};

	Vertex(const glm::vec3& position, const glm::vec2& textureCoord) :
		pos(position),
		textureCoords(textureCoord)
	{};

	Vertex(const glm::vec3& position, const glm::vec3& normal, const glm::vec2& textureCoord) :
		pos(position),
		normals(normal),
		textureCoords(textureCoord)
	{};

	Vertex(float pos_x, float pos_y, float pos_z) :
		pos(pos_x, pos_y, pos_z)
	{};

	Vertex(float pos_x, float pos_y, float pos_z, float norm_x, float norm_y, float norm_z) :
		pos(pos_x, pos_y, pos_z),
		normals(norm_x, norm_y, norm_z)
	{};

	Vertex(float pos_x, float pos_y, float pos_z, float text_x, float text_y) :
		pos(pos_x, pos_y, pos_z),
		textureCoords(text_x, text_y)
	{};

	Vertex(float pos_x, float pos_y, float pos_z, float norm_x, float norm_y, float norm_z, float text_x, float text_y) :
		pos(pos_x, pos_y, pos_z),
		normals(norm_x, norm_y, norm_z),
		textureCoords(text_x, text_y)
	{};
};
