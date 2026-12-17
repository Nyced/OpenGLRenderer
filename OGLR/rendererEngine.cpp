#include "rendererEngine.h"	
#include <stdexcept>
#include <iostream>

namespace OGLR {

Renderer::Renderer(CreateRendererInfo createInfo)
	:m_targetWindow(createInfo.createWindowInfo)
{
	// if glad fails to initialize then there is some problem upstream with the glad itself, nothing this class could fix about it
	if (!initGlad())
		throw std::runtime_error("Renderer failed to initialize glad");

	setViewportDimensions(createInfo.createWindowInfo.width, createInfo.createWindowInfo.height);
	setWindowSizeCallback();
}

OGLR::Window& Renderer::getWindow()
{
	return m_targetWindow;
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