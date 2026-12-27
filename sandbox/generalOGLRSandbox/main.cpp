// TODO make a proper single include
#include "engine.h"
#include "drawContext.h"

// ==== An example of user defined object with its own draw logic ====
// to see object interface see object.h
// This uses custom shader "Fancy" which is created later in main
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
	// CreateInfo. Engine create info was a good diea because it makes setting all the parameters easy
	// Giving each object its own createInfo was a BAD idea because now user has too much control and Engine has too little
	// For example there is no need to give user control over render size separately from window size
	// This should have been done inside engine by engine
	// TODO remove most of Create*Info structs and their usage, obly leaving the CreateEngineInfo
	// Basic shader is the shader each object will be drawn with unless it changes that inside its draw logic
	// Like for example FancyEntity changes the shader to a Fancy shader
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

	// Creating engine. This is the orchestrator of all the drawing later
	// Since glad is initialized when engine is created it needs to be done early. Makes sense anyway
	OGLR::Engine engine{ engineCreateInfo };
	
	auto& window{ engine.getWindow() };

	// creating a shader. A little verbose process
	// TODO add overloads for single line shader creation 
	// something like engine.addShader(name, path, path)
	// Giving a name to a shader lets objets decide what shader they need without knowing nothing about it
	const auto shadersPath{ std::filesystem::path{ SHADERS_DIR } };

	auto vertexPath{ shadersPath / "basic.vert" };
	auto fragmentPath{ shadersPath / "basic.frag" };
	OGLR::VertexShader vertexShader{ vertexPath };
	OGLR::FragmentShader fragmentShader{ fragmentPath };
	OGLR::ShaderProgram shaderProgram{ vertexShader, fragmentShader };
	engine.addShader("Basic", std::move(shaderProgram));

	// An example of custom shader used by a custom object
	auto fancyVertexPath{ shadersPath / "fancy.vert" };
	auto fancyFragmentPath{ shadersPath / "fancy.frag" };
	OGLR::VertexShader fancyVertexShader{ fancyVertexPath };
	OGLR::FragmentShader fancyFragmentShader{ fancyFragmentPath };
	OGLR::ShaderProgram fancyShaderProgram{ fancyVertexShader, fancyFragmentShader };
	engine.addShader("Fancy", std::move(fancyShaderProgram));

	// Meshes right now are simply copied around. A huge memory sink
	// TODO (later) implement better ways to manage memory of meshes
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

	// Scenes are objects that store other objects
	// This is one (and so far only, if not counting the ObjectI itself) object implementation
	// Its basic because engine knows about its implementation and uses its funcitons
	// Since this strongly couples engines to this object usage of such should be kept to a minimum
	// But with scenes you really need to do it if you want to keep resetting to the base shader
	// Well you dont have to there are ways to keep resetting to it but i wont be doing that
	OGLR::Scene scene1{ "Scene 1" };
	OGLR::Scene scene2{ "Scene 2" };

	// Adding objects to a scene. A scene owns an object
	scene1.createObject<OGLR::Entity>(mesh1);
	scene2.createObject<FancyEntity>(mesh2);
	// example of adding already existing objects for more complex object creation logic
	//scene2.addObject(std::make_unique<FancyEntity>(mesh2));

	// bunch of time keeping variables just to switch which mesh is drawn every second
	// TODO use engine's time rather than getting own glfwTime
	// TODO implement delta time in engine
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

		
		// Actual drawing happens here. Neatly in a single call
		if (wrongTriangle)
			engine.drawFrameOnScreen(scene2);
		else
			engine.drawFrameOnScreen(scene1);

		pastTime = currentTime;
		
	}
}