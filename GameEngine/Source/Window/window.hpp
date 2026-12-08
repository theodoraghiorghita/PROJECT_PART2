#pragma once
#include <iostream>
#include <string>

#include <glew/glew.h>
#include <glfw/glfw3.h>

class Window
{
	private:
		static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
		static void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
		static void cursorPositionCallback(GLFWwindow* window, double xpos, double ypos);
		static void framebufferSizeCallback(GLFWwindow* window, int width, int height);

		std::string name;
		int width, height;
		GLFWwindow* window = nullptr;

		bool keys[GLFW_KEY_LAST + 1]{};
		bool mouseButtons[GLFW_MOUSE_BUTTON_LAST + 1]{};
		double xpos = 0.0;
		double ypos = 0.0;

		void init();
	
	public:
		Window(const std::string& name, int width, int height);
		~Window();

		Window(const Window&) = delete;
		Window& operator=(const Window&) = delete;

		GLFWwindow* getWindow();

		void pollEvents();
		void present();
		bool shouldClose() const;
		void clear();

		void getMousePos(double& xpos, double& ypos) const;
		bool isPressed(int key) const;
		bool isMousePressed(int button) const;

		int getWidth();
		int getHeight();
};
