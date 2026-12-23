#include "engine.h"

namespace OGLR{

Engine::Engine(CreateEngineInfo createInfo)
	: m_targetWindow{ createInfo.createWindowInfo }
	, m_renderer{ createInfo.createRenderInfo }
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

void Engine::drawScene(const Scene& scene)
{
	OGLR::Window::clear();

	scene.draw(getRenderer());

	getWindow().swapBuffers();
	OGLR::Window::pollEvents();
}

} // namespace OGLR