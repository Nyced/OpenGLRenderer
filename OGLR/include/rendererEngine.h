#pragma once
#include "glad/glad.h"
#include "GLFWWindow.h"

namespace OGLR {

class Renderer
{
public:
	Renderer();

private:
	// returns true on successfull glad load and false on fail
	bool initGlad();

	void setViewportDimensions(int width, int height);

	OGLR::Window m_targerWindow{};
};

} // namespace OGLR