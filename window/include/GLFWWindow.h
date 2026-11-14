#pragma once

#include <GLFW/glfw3.h>
#include <string>

namespace OGLR {

struct CreateWindowInfo
{
	int contextVersionMajor{};
	int contextVersionMinor{};
	int openGLProfile{};

	int width{};
	int height{};
	std::string title{};
};

class Window
{
public:
	Window();
	Window(CreateWindowInfo createInfo);

private:
	void initGlfw(CreateWindowInfo createInfo);

	[[nodiscard("This function does not set the m_window member variable itself.")]]
	GLFWwindow* createGlfwWindow(CreateWindowInfo createInfo);

	GLFWwindow* setWindow(GLFWwindow* window);

	GLFWwindow* m_window = nullptr;
};

} // namespace OGLR