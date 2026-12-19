#include "GLFWWindow.h"

#include <stdexcept>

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
	setWindow(createGlfwWindow(createInfo));
	glfwSetWindowUserPointer(m_window, this);
}

Window::~Window()
{
	glfwTerminate();
}

void Window::setWindowSizeCallback(WindowSizeCallback callback)
{
	m_sizeCallback = std::move(callback);

	// creating a stateless C compatible lambda. Really all this does is
	// glfwWindow calls this OGLR::Window's member callable variable
	auto callbackLambda = [](GLFWwindow* window, int width, int height) {
		auto self = static_cast<Window*>(glfwGetWindowUserPointer(window));
		if (self && self->m_sizeCallback)
			self->m_sizeCallback(width, height);
		};
	glfwSetFramebufferSizeCallback(m_window, callbackLambda);
}

bool Window::getShouldClose()
{
	return glfwWindowShouldClose(m_window);
}

void Window::swapBuffers()
{
	glfwSwapBuffers(m_window);
}

void Window::clear(GLbitfield mask)
{
	glClear(mask);
}

void Window::pollEvents()
{
	glfwPollEvents();
}

void Window::initGlfw(CreateWindowInfo createInfo)
{
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, createInfo.contextVersionMajor);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, createInfo.contextVersionMinor);
	glfwWindowHint(GLFW_OPENGL_PROFILE, createInfo.openGLProfile);
}

GLFWwindow* Window::createGlfwWindow(CreateWindowInfo createInfo)
{
	GLFWwindow* window{ glfwCreateWindow(createInfo.width, createInfo.height, createInfo.title.data(), NULL, NULL)};

	if (window == nullptr || window == NULL)
	{
		glfwTerminate();
		throw std::runtime_error("failed to create GLFW window");
	}

	return window;
}

GLFWwindow* Window::setWindow(GLFWwindow* window)
{
	m_window = window;
	glfwMakeContextCurrent(window);
	return window;
}

}