#pragma once
#include "glad/glad.h"
#include "GLFWWindow.h"
#include "object.h"
#include "shaders.h"

namespace OGLR {

struct CreateRendererInfo
{
	OGLR::CreateWindowInfo createWindowInfo{};
};

class Renderer
{
public:
	Renderer(CreateRendererInfo createInfo);

	OGLR::Window& getWindow();

private:
	// returns true on successfull glad load and false on fail
	bool initGlad();

	// right now this is setting a global state of all glad
	// TODO possibly make it so that each renderer stores its own viewport dimensions vector
	// and sets it whenever it wants to do so. But would it really be an issue? We see later ig
	void setViewportDimensions(int width, int height);
	void setWindowSizeCallback();

	OGLR::Window m_targetWindow{};
};

} // namespace OGLR