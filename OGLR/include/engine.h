#pragma once
#include "glad/glad.h"
#include "GLFWWindow.h"
#include "mesh.h"
#include "shaders.h"
#include "renderer.h"
#include "object.h"

namespace OGLR {

struct CreateEngineInfo
{
	CreateRendererInfo createRenderInfo{};
	CreateWindowInfo createWindowInfo{};
};

class Engine
{
public:
	Engine(CreateEngineInfo createInfo);

	Window& getWindow();
	Renderer& getRenderer();

	void drawScene(const Scene& scene);
private:
	Window m_targetWindow;
	Renderer m_renderer;
	// TODO add other things alongside renderer that could be used alongside for rendering
	// Like for example a shader manager
};

} // namespace OGLR