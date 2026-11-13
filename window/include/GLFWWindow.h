#pragma once

#include <GLFW/glfw3.h>

namespace OGLR {

class Window
{
public:
	Window();

private:
	void initGlfw(int versionMajor, int versionMinor, int openGLProfile);

	GLFWwindow* m_window = nullptr;
};

} // namespace OGLR