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
}

void DrawContext::draw(const Mesh& mesh)
{
}

} // namespace OGLR