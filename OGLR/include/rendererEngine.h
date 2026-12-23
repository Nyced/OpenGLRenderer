#pragma once
#include "glad/glad.h"
#include "GLFWWindow.h"
#include "mesh.h"
#include "shaders.h"

namespace OGLR {

// returns true on successfull glad load and false on fail
bool initGlad();

struct CreateRendererInfo
{
	int viewportWidth{};
	int viewportHeight{};
	// TODO add shader info
};

class Renderer
{
public:
	Renderer(CreateRendererInfo createInfo);
	WindowSizeCallback getWindowSizeCallback();
	void drawMesh(const Mesh& mesh) const;
private:

	// right now this is setting a global state of all glad
	// TODO possibly make it so that each renderer stores its own viewport dimensions vector
	// and sets it whenever it wants to do so. But would it really be an issue? We see later ig
	void setViewportDimensions(int width, int height);
};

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
private:
	Window m_targetWindow;
	Renderer m_renderer;
};

} // namespace OGLR