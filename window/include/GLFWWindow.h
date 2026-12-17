#pragma once

#include <GLFW/glfw3.h>
#include <string>
#include <functional>

namespace OGLR {
using WindowSizeCallback = std::move_only_function<void(int width, int height)>;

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


	void setWindowSizeCallback(WindowSizeCallback callback);

private:
	void initGlfw(CreateWindowInfo createInfo);

	[[nodiscard("This function does not set the m_window member variable itself.")]]
	GLFWwindow* createGlfwWindow(CreateWindowInfo createInfo);

	GLFWwindow* setWindow(GLFWwindow* window);

	GLFWwindow* m_window = nullptr;


	WindowSizeCallback m_sizeCallback{};
};

} // namespace OGLR