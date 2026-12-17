#include "rendererEngine.h"	

int main()
{
	OGLR::CreateWindowInfo windowCreateInfo{
		.contextVersionMajor = 3,
		.contextVersionMinor = 3,
		.openGLProfile = GLFW_OPENGL_CORE_PROFILE,
		.width = 800,
		.height = 600,
		.title = "Hello, OGLR!"
	};

	OGLR::CreateRendererInfo rendererCreateInfo{
		.createWindowInfo = windowCreateInfo
	};

	OGLR::Renderer renderer{ rendererCreateInfo };
	OGLR::Window& window{ renderer.getWindow() };

	while (!window.getShouldClose())
	{
		window.swapBuffers();
		OGLR::Window::pollEvents();
	}
}