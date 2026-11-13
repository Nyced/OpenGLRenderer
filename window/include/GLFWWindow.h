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

	GLFWwindow* m_window = nullptr;
};

} // namespace OGLR