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
	OGLR::Mesh mesh{ {
			OGLR::Vertex{.position = {-0.5f, -0.5f, +0.0f}},
			OGLR::Vertex{.position = {+0.5f, -0.5f, +0.0f}},
			OGLR::Vertex{.position = {+0.0f, +0.5f, +0.0f}},
	} };

	auto shadersPath{ std::filesystem::path{"C:/"} / "Users" / "Nikita" / "source" / "repos" / "OpenGLRenderer" / "shaders" };
	auto vertexPath{ shadersPath / "basic.vert" };
	auto fragmentPath{ shadersPath / "basic.frag" };
	
	OGLR::VertexShader vertexShader{ vertexPath };
	OGLR::FragmentShader fragmentShader{ fragmentPath };

	OGLR::ShaderProgram shaderProgram{ vertexShader, fragmentShader };

	while (!window.getShouldClose())
	{
		window.swapBuffers();
		OGLR::Window::pollEvents();
	}
}