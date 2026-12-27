#include "renderer.h"	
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

void Renderer::setClearColor(Color color)
{
	glClearColor(color.r, color.g, color.b, color.a);
}

void Renderer::clearWithColor()
{
	glClear(GL_COLOR_BUFFER_BIT);
}

void Renderer::setShader(ShaderProgram* shader)
{
	m_shader = shader;
	if (shader)
		m_shader->use();
	else
		ShaderProgram::unbindAllShaders();
}

ShaderProgram* Renderer::getShader() const
{
	return m_shader;
}

} // namespace OGLR