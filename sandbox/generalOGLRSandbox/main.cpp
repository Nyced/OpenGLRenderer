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
		.viewportWidth = 800,
		.viewportHeight = 600
	};

	OGLR::CreateEngineInfo engineCreateInfo{
		.createRenderInfo = rendererCreateInfo,
		.createWindowInfo = windowCreateInfo
	};

	OGLR::Engine engine{ engineCreateInfo };
	
	auto& window{ engine.getWindow() };

	OGLR::Mesh mesh1{ {
			OGLR::Vertex{.position = {-0.5f, -0.5f, +0.0f}},
			OGLR::Vertex{.position = {+0.5f, -0.5f, +0.0f}},
			OGLR::Vertex{.position = {+0.0f, +0.5f, +0.0f}},
	} };

	OGLR::Mesh mesh2{ {
			OGLR::Vertex{.position = {-0.5f, +0.5f, +0.0f}},
			OGLR::Vertex{.position = {+0.5f, +0.5f, +0.0f}},
			OGLR::Vertex{.position = {+0.0f, -0.5f, +0.0f}},
	} };

	auto shadersPath{ std::filesystem::path{"C:/"} / "Users" / "Nikita" / "source" / "repos" / "OpenGLRenderer" / "shaders" };
	auto vertexPath{ shadersPath / "basic.vert" };
	auto fragmentPath{ shadersPath / "basic.frag" };
	
	OGLR::VertexShader vertexShader{ vertexPath };
	OGLR::FragmentShader fragmentShader{ fragmentPath };

	OGLR::ShaderProgram shaderProgram{ vertexShader, fragmentShader };

	double pastTime{ glfwGetTime() };
	double timeSinceSwitch{};
	bool wrongTriangle{};
	while (!window.getShouldClose())
	{
		double currentTime = glfwGetTime();
		double dt = currentTime - pastTime;
		timeSinceSwitch += dt;

		if (timeSinceSwitch > 1)
		{
			timeSinceSwitch = 0;
			wrongTriangle = !wrongTriangle;
		}


		if (wrongTriangle)
			mesh2.bindVertexArray();
		else
			mesh1.bindVertexArray();
		

		OGLR::Window::clear();
		glUseProgram(shaderProgram.getID());
		glDrawArrays(GL_TRIANGLES, 0, 3);
		window.swapBuffers();
		OGLR::Window::pollEvents();

		pastTime = currentTime;
		
	}
}