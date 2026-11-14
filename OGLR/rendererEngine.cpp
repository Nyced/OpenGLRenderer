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

} // namespace OGLR