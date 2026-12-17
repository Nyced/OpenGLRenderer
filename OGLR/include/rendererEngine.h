#pragma once
#include "glad/glad.h"
#include "GLFWWindow.h"

namespace OGLR {

struct CreateRendererInfo
{
	OGLR::CreateWindowInfo createWindowInfo{};
};

class Renderer
{
public:
	Renderer(CreateRendererInfo createInfo);

private:
	// returns true on successfull glad load and false on fail
	bool initGlad();

	void setViewportDimensions(int width, int height);

	OGLR::Window m_targerWindow{};
};

} // namespace OGLR