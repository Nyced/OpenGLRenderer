#include "drawContext.h"

namespace OGLR
{

DrawContext::DrawContext(Engine& engine)
	:m_engine{engine}
{ }

bool DrawContext::hasShader(ShaderID shader)
{
	// TODO implement me
	return false;
}

bool DrawContext::setShader(ShaderID shader)
{
	// TODO implement me
	return false;
}

bool DrawContext::setUniform(UniformID uniform, float value)
{
	m_engine.setUniform(uniform, value);
}

bool DrawContext::setUniform(UniformID uniform, int value)
{
	m_engine.setUniform(uniform, value);
}

bool DrawContext::setUniform(UniformID uniform, unsigned int value)
{
	m_engine.setUniform(uniform, value);
}

bool DrawContext::setUniform(UniformID uniform, glm::vec3 value)
{
	m_engine.setUniform(uniform, value);
}

bool DrawContext::setUniform(UniformID uniform, float x, float y, float z)
{
	m_engine.setUniform(uniform, x, y, z);
}

void DrawContext::draw(const std::vector<std::unique_ptr<ObjectI>>& objects)
{
	m_engine.drawObjects(objects);
}

void DrawContext::draw(const Mesh& mesh)
{
	m_engine.drawMesh(mesh);
}

} // namespace OGLR