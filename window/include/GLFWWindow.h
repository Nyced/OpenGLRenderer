#pragma once

#include <GLFW/glfw3.h>

namespace OGLR {

class Window
{
public:
	Window();

private:
	GLFWwindow* m_window = nullptr;
};

} // namespace OGLR