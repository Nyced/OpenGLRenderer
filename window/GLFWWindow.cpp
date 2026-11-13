#include "GLFWWindow.h"

namespace OGLR {
// Some default window settings
// TODO Make settings into parameters instead of global constants
// Probably using CreateWindowInfo struct is good idea

constexpr int WINDOW_CONTEXT_VERSION_MAJOR{ 3 };
constexpr int WINDOW_CONTEXT_VERSION_MINOR{ 3 };
constexpr int WINDOW_OPENGL_PROFILE{ GLFW_OPENGL_CORE_PROFILE };

Window::Window()
{
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, WINDOW_CONTEXT_VERSION_MAJOR);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, WINDOW_CONTEXT_VERSION_MINOR);
	glfwWindowHint(GLFW_OPENGL_PROFILE, WINDOW_OPENGL_PROFILE);
}

}