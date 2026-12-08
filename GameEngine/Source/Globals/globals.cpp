#include "globals.hpp"

Window window("Game Engine", 800, 800);

glm::vec3 lightPos = glm::vec3(-50.0f, 0.0f, -50.0f);
glm::vec3 lightColor = glm::vec3(1.0f);
glm::vec3 lightScale = glm::vec3(0.25f);

double deltaTime = 0.0f;
double lastFrame = 0.0f;

glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 25.0f);
glm::vec3 cameraDir = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

Camera camera(cameraPos, cameraDir, cameraUp);
