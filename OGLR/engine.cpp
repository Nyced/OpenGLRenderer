#include "engine.h"
#include "drawContext.h"

namespace OGLR{

Engine::Engine(CreateEngineInfo createInfo)
	: m_targetWindow{ createInfo.createWindowInfo }
	, m_shaderManager{}
	, m_renderer{ createInfo.createRenderInfo }
	, m_baseShaderID{createInfo.baseShader}
{
	// if glad fails to initialize then there is some problem upstream with the glad itself, nothing this class could fix about it
	if (!initGlad())
		throw std::runtime_error("Engine failed to initialize glad");

	// set window size callback to call renderer's size callback
	m_targetWindow.setWindowSizeCallback(m_renderer.getWindowSizeCallback());

	setClearColor(createInfo.clearColor);
}

Window& Engine::getWindow()
{
	return m_targetWindow;
}

Renderer& Engine::getRenderer()
{
	return m_renderer;
}

DrawContext Engine::getContext()
{
	return DrawContext( *this );
}

void Engine::drawObjects(const std::vector<std::unique_ptr<ObjectI>>& objects)
{
	DrawContext context{ getContext() };
	auto baseShader{ m_shaderManager.getShader(m_baseShaderID) };
	if (baseShader == nullptr)
		throw std::runtime_error("Tried drawing, but no fitting shader for base shader was found!");

	for (const auto& objectPtr : objects)
	{
		setShader(m_baseShaderID);
		objectPtr.get()->draw(context);
	}
}

void Engine::drawScene(const Scene& scene)
{
	drawObjects(scene.getAllObjects());
}

void Engine::drawFrameOnScreen(const Scene& scene)
{
	OGLR::Window::clear();

	drawScene(scene);

	getWindow().swapBuffers();
	OGLR::Window::pollEvents();
}

void Engine::drawMesh(const Mesh& mesh)
{
	m_renderer.drawMesh(mesh);
}

void Engine::setClearColor(Color color)
{
	m_renderer.setClearColor(color);
}

void Engine::clearFrameWithColor()
{
	m_renderer.clearWithColor();
}

bool Engine::hasShader(ShaderID shader)
{
	auto shaderProgram{ m_shaderManager.getShader(shader) };
	if (shaderProgram == nullptr)
		return false;
	else
		return true;
}

bool Engine::setShader(ShaderID shader)
{
	auto shaderProgram{ m_shaderManager.getShader(shader) };
	if (shaderProgram == nullptr)
		return false;

	m_renderer.setShader(shaderProgram);
	setShaderUniformsBasicData();
	return true;
}

void Engine::setUniform(UniformID uniform, float value)
{
	auto shader{ m_renderer.getShader() };
	if (!shader)
		return;
	shader->setUniform(uniform, value);
}

void Engine::setUniform(UniformID uniform, int value)
{
	auto shader{ m_renderer.getShader() };
	if (!shader)
		return;
	shader->setUniform(uniform, value);
}

void Engine::setUniform(UniformID uniform, unsigned int value)
{
	auto shader{ m_renderer.getShader() };
	if (!shader)
		return;
	shader->setUniform(uniform, value);
}

void Engine::setUniform(UniformID uniform, glm::vec3 value)
{
	auto shader{ m_renderer.getShader() };
	if (!shader)
		return;
	shader->setUniform(uniform, value);
}

void Engine::setUniform(UniformID uniform, float x, float y, float z)
{
	auto shader{ m_renderer.getShader() };
	if (!shader)
		return;
	shader->setUniform(uniform, x, y, z);
}

bool Engine::addShader(ShaderID ID, ShaderProgram&& shader)
{
	return m_shaderManager.addShader(ID, std::move(shader));
}

void Engine::setShaderUniformsBasicData()
{
	auto shader{ m_renderer.getShader() };
	if (!shader)
		return;

	if (shader->hasUniform("time"))
		shader->setUniform("time", static_cast<float>(glfwGetTime()));
}

} // namespace OGLR