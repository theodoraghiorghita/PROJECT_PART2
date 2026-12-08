#include "window.hpp"
#include <cstdlib>

Window::Window(const std::string& name, int width, int height)
	: name(name), width(width), height(height)
{
	init();
}

Window::~Window()
{
	if (window != nullptr)
	{
		glfwDestroyWindow(window);
		window = nullptr;
	}

	glfwTerminate();
}

void Window::init()
{
	if (!glfwInit())
	{
		std::cout << "Error initializing glfw!" << std::endl;
		std::exit(EXIT_FAILURE);
	}
	else
	{
		std::cout << "Successfully initialized glfw." << std::endl;
	}

	#ifdef __APPLE__
		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
		glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	#endif

	window = glfwCreateWindow(width, height, name.c_str(), NULL, NULL);

	if (window == NULL)
	{
		std::cout << "Failed to create a GLFW window!" << std::endl;
		glfwTerminate();
		std::exit(EXIT_FAILURE);
	}

	glfwMakeContextCurrent(window);

	//glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glfwSetWindowUserPointer(window, this);
	glfwSetKeyCallback(window, Window::keyCallback);
	glfwSetMouseButtonCallback(window, Window::mouseButtonCallback);
	glfwSetCursorPosCallback(window, Window::cursorPositionCallback);

	if (glewInit() != GLEW_OK)
	{
		std::cout << "Error initializing glew!" << std::endl;
		glfwDestroyWindow(window);
		window = nullptr;
		glfwTerminate();
		std::exit(EXIT_FAILURE);
	}
	else
	{
		std::cout << "Successfully initialized glew." << std::endl;
	}

	std::cout << "Open GL " << glGetString(GL_VERSION) << std::endl << std::endl;

	glfwSetFramebufferSizeCallback(window, Window::framebufferSizeCallback);
	glfwGetFramebufferSize(window, &width, &height);
	glViewport(0, 0, width, height);
}

void Window::pollEvents()
{
	glfwPollEvents();
}

void Window::present()
{
	glfwSwapBuffers(window);
}

bool Window::shouldClose() const
{
	return window == nullptr || glfwWindowShouldClose(window) == GLFW_TRUE;
}

void Window::clear()
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

GLFWwindow* Window::getWindow()
{
	return window;
}

int Window::getWidth()
{
	return width;
}

int Window::getHeight()
{
	return height;
}

void Window::getMousePos(double& xpos, double& ypos) const
{
	xpos = this->xpos;
	ypos = this->ypos;
}

bool Window::isPressed(int key) const
{
	if (key < 0 || key > GLFW_KEY_LAST)
		return false;

	return keys[key];
}

bool Window::isMousePressed(int button) const
{
	if (button < 0 || button > GLFW_MOUSE_BUTTON_LAST)
		return false;

	return mouseButtons[button];
}

void Window::keyCallback(GLFWwindow* nativeWindow, int key, int, int action, int)
{
	Window* self = static_cast<Window*>(glfwGetWindowUserPointer(nativeWindow));
	if (self == nullptr || key < 0 || key > GLFW_KEY_LAST)
		return;

	if (action == GLFW_RELEASE)
		self->keys[key] = false;
	else if (action == GLFW_PRESS || action == GLFW_REPEAT)
		self->keys[key] = true;
}

void Window::mouseButtonCallback(GLFWwindow* nativeWindow, int button, int action, int)
{
	Window* self = static_cast<Window*>(glfwGetWindowUserPointer(nativeWindow));
	if (self == nullptr || button < 0 || button > GLFW_MOUSE_BUTTON_LAST)
		return;

	if (action == GLFW_PRESS)
		self->mouseButtons[button] = true;
	else if (action == GLFW_RELEASE)
		self->mouseButtons[button] = false;
}

void Window::cursorPositionCallback(GLFWwindow* nativeWindow, double xpos, double ypos)
{
	Window* self = static_cast<Window*>(glfwGetWindowUserPointer(nativeWindow));
	if (self == nullptr)
		return;

	self->xpos = xpos;
	self->ypos = ypos;
}

void Window::framebufferSizeCallback(GLFWwindow* nativeWindow, int width, int height)
{
	Window* self = static_cast<Window*>(glfwGetWindowUserPointer(nativeWindow));
	if (self == nullptr)
		return;

	self->width = width;
	self->height = height;
	glViewport(0, 0, width, height);
}