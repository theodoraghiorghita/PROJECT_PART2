#include "camera.hpp"

void Camera::translateFront(float speed)
{
	position += viewDirection * speed;
}

void Camera::translateBack(float speed)
{
	position -= viewDirection * speed;
}

void Camera::translateUp(float speed)
{
	// task
}

void Camera::translateDown(float speed)
{
	// task
}

void Camera::translateLeft(float speed)
{

}

void Camera::translateRight(float speed)
{

}

void Camera::rotateOx(float angle)
{
	viewDirection = glm::normalize(glm::vec3((glm::rotate(glm::mat4(1.0f), angle, right) * glm::vec4(viewDirection, 1))));
	up = glm::normalize(glm::cross(right, viewDirection));
	right = glm::cross(viewDirection, up);
}

void Camera::rotateOy(float angle)
{
	// task
}