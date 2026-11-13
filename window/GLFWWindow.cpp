#include "GLFWWindow.h"


namespace OGLR {


Window::Window()
	: Window(CreateWindowInfo{
	.contextVersionMajor = 3,
	.contextVersionMinor = 3,
	.openGLProfile = GLFW_OPENGL_CORE_PROFILE,
	.width = 800,
	.height = 600,
	.title = "window"
		})
{ }

Window::Window(CreateWindowInfo createInfo)
{
	initGlfw(createInfo);
}

void Window::initGlfw(CreateWindowInfo createInfo)
{
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, createInfo.contextVersionMajor);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, createInfo.contextVersionMinor);
	glfwWindowHint(GLFW_OPENGL_PROFILE, createInfo.openGLProfile);
}

}