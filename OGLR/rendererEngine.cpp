#include "rendererEngine.h"	
#include <stdexcept>
#include <iostream>

namespace OGLR {

bool initGlad()
	:m_targetWindow(createInfo.createWindowInfo)
{
	static bool gladInitialized{ false };

	if (gladInitialized)
		return true;

Window& Renderer::getWindow()
{
	return m_targetWindow;
}

bool Renderer::initGlad()
{
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
		return false;

	gladInitialized = true;
	return true;
}

void Renderer::setViewportDimensions(int width, int height)
{
	glViewport(0, 0, width, height);
}

void Renderer::setWindowSizeCallback()
{
	m_targetWindow.setWindowSizeCallback(
		[this](int width, int height)
		{
			this->setViewportDimensions(width, height);
		}
	);
}

} // namespace OGLR