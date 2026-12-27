#include "engine.h"
#include "drawContext.h"

#ifdef _WIN32
const auto shadersPath{ std::filesystem::path{"C:/"} / "Users" / "Nikita" / "source" / "repos" / "OpenGLRenderer" / "shaders" };
#elif __linux__
const auto shadersPath{ std::filesystem::path{"/"} / "home" / "nikita" / "Dev" / "repos" / "OpenGLRenderer" / "shaders"};
#endif

class FancyEntity : public OGLR::Entity
{
public:
	FancyEntity(OGLR::Mesh& mesh) : Entity(mesh) {}

	void draw(OGLR::DrawContext& context) const override
	{
		context.setShader("Fancy");
		context.setUniform("fancyColor", glm::vec3(0.96, 0.86, 0.56));
		Entity::draw(context);
	}
};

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
		.baseShader = "Basic",
		.createRenderInfo = rendererCreateInfo,
		.createWindowInfo = windowCreateInfo,
		.clearColor = OGLR::Color(0.3, 0.2, 0.3, 1.0)
	};

	OGLR::Engine engine{ engineCreateInfo };
	
	auto& window{ engine.getWindow() };

	auto vertexPath{ shadersPath / "basic.vert" };
	auto fragmentPath{ shadersPath / "basic.frag" };
	OGLR::VertexShader vertexShader{ vertexPath };
	OGLR::FragmentShader fragmentShader{ fragmentPath };
	OGLR::ShaderProgram shaderProgram{ vertexShader, fragmentShader };
	engine.addShader("Basic", std::move(shaderProgram));

	auto fancyVertexPath{ shadersPath / "fancy.vert" };
	auto fancyFragmentPath{ shadersPath / "fancy.frag" };
	OGLR::VertexShader fancyVertexShader{ fancyVertexPath };
	OGLR::FragmentShader fancyFragmentShader{ fancyFragmentPath };
	OGLR::ShaderProgram fancyShaderProgram{ fancyVertexShader, fancyFragmentShader };
	engine.addShader("Fancy", std::move(fancyShaderProgram));

	OGLR::Mesh mesh1{ {
			OGLR::Vertex{.position = {-0.5f, -0.5f, +0.0f}},
			OGLR::Vertex{.position = {+0.5f, -0.5f, +0.0f}},
			OGLR::Vertex{.position = {+0.0f, +0.5f, +0.0f}},
	} };

	OGLR::Mesh mesh2{ {
			OGLR::Vertex{.position = {+0.5f, +0.5f, +0.0f}},
			OGLR::Vertex{.position = {+0.5f, -0.5f, +0.0f}},
			OGLR::Vertex{.position = {-0.5f, -0.5f, +0.0f}},
			OGLR::Vertex{.position = {-0.5f, +0.5f, +0.0f}},
	},	{
			0, 1, 3,
			1, 2, 3
	}};

	OGLR::Scene scene1{ "Scene 1" };
	OGLR::Scene scene2{ "Scene 2" };

	scene1.createObject<OGLR::Entity>(mesh1);
	scene2.createObject<FancyEntity>(mesh2);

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
			engine.drawFrameOnScreen(scene2);
		else
			engine.drawFrameOnScreen(scene1);

		pastTime = currentTime;
		
	}
}