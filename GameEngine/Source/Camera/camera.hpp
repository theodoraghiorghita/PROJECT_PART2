#pragma once

#include <glm/glm.hpp>
#include <glm/gtx/transform.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Camera
{
	public:
		glm::vec3 position { 0.0f, 0.0f, 100.0f };
		glm::vec3 viewDirection{ 0.0f, 0.0f, -1.0f };
		glm::vec3 up{ 0.0f, 1.0f, 0.0f };
		glm::vec3 right{ glm::cross(viewDirection, up) };

		Camera() {};
		Camera(glm::vec3 position) :
			position(position),
			right(glm::cross(viewDirection, up))
		{};
		Camera(glm::vec3 position, glm::vec3 viewDirection, glm::vec3 up) :
			position(position),
			viewDirection(glm::normalize(viewDirection)),
			up(glm::normalize(up)),
			right(glm::normalize(glm::cross(viewDirection, up)))
		{};
		~Camera() {};

		void translateFront(float speed);
		void translateBack(float speed);
		void translateUp(float speed);
		void translateDown(float speed);
		void translateLeft(float speed);
		void translateRight(float speed);

		void rotateOx(float angle);
		void rotateOy(float angle);
};