#pragma once
#include "glad/glad.h"
#include "GLFWWindow.h"

namespace OGLR {

class Renderer
{
public:
	Renderer();

private:
	OGLR::Window m_targerWindow{};
};

} // namespace OGLR