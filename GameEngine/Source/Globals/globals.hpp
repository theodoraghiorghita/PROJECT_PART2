#pragma once

#include "glew/glew.h"
#include "glfw/glfw3.h"

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"

#include "../Camera/camera.hpp"
#include "../Window/window.hpp"

// Globals are only declared here, for their initial values go to globals.cpp
// If you want to make it cleaner try to upgrade the cpp version to 17 or later and use a namespace

extern Window window;

extern glm::vec3 lightPos;
extern glm::vec3 lightColor;
extern glm::vec3 lightScale;

extern double deltaTime;
extern double lastFrame;

extern Camera camera;