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

	// TODO This was bad idea. We basically have 0 controll over what do we draw. 
	// I really should have Engine draw everything 1 by 1 by getting each kid from a scene
	// To be able to draw children the context parameter passed to object should simply call draw scene itself on the engine
	// This way Engine actually has controll over drawing process
	// Maybe add a function to context class that would allow object to draw scenes? 
	// That way we dont have to expose engine itself, but only the drawscene functionality
	scene.draw(getRenderer());

	getWindow().swapBuffers();
	OGLR::Window::pollEvents();
}

} // namespace OGLR