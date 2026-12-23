#include "rendererEngine.h"	
#include <stdexcept>
#include <iostream>

namespace OGLR {

bool initGlad()
{
	static bool gladInitialized{ false };

	if (gladInitialized)
		return true;

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
		return false;

	gladInitialized = true;
	return true;
}


// ==== Renderer ====

Renderer::Renderer(CreateRendererInfo createInfo)
{
	// if glad fails to initialize then there is some problem upstream with the glad itself, nothing this class could fix about it
	if (!initGlad())
		throw std::runtime_error("Renderer failed to initialize glad");
	setViewportDimensions(createInfo.viewportWidth, createInfo.viewportHeight);
}

void Renderer::setViewportDimensions(int width, int height)
{
	glViewport(0, 0, width, height);
}

WindowSizeCallback Renderer::getWindowSizeCallback()
{
	return[this](int width, int height)
		{
			this->setViewportDimensions(width, height);
		};
}

void Renderer::drawMesh(const Mesh& mesh) const
{
	mesh.bindVertexArray();
	glDrawElements(GL_TRIANGLES, mesh.getNumVertices(), GL_UNSIGNED_INT, 0);
}


// ==== Engine ====

Engine::Engine(CreateEngineInfo createInfo)
	: m_targetWindow{ createInfo.createWindowInfo }
	, m_renderer{createInfo.createRenderInfo}
{
	// if glad fails to initialize then there is some problem upstream with the glad itself, nothing this class could fix about it
	if (!initGlad())
		throw std::runtime_error("Engine failed to initialize glad");
	
	// set window size callback to call renderer's size callback
	m_targetWindow.setWindowSizeCallback(m_renderer.getWindowSizeCallback());
}

Window& Engine::getWindow()
{
	return m_targetWindow;
}

Renderer& Engine::getRenderer()
{
	return m_renderer;
}



} // namespace OGLR