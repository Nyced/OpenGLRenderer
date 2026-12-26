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

void DrawContext::draw(const std::vector<std::unique_ptr<ObjectI>>& objects)
{
	m_engine.drawObjects(objects);
}

void DrawContext::draw(const Mesh& mesh)
{
	m_engine.drawMesh(mesh);
}

} // namespace OGLR