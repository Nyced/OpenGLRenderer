#include "rendererEngine.h"	

namespace OGLR {

Renderer::Renderer()
	:m_targerWindow()
{

}

bool Renderer::initGlad()
{
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
		return false;

	return true;
}

void Renderer::setViewportDimensions(int width, int height)
{
	glViewport(0, 0, width, height);
}

} // namespace OGLR