#include "shaderManager.h"

namespace OGLR
{
ShaderManager::ShaderManager(CreateShaderManagerInfo info)
	:m_shaders{info.shaders}
{ }

bool ShaderManager::addShader(ShaderID name, ShaderProgram&& shader)
{
	if (m_shaders.contains(name))
		return false;
	m_shaders.emplace(name, std::move(shader));
	return true;
}
ShaderProgram* ShaderManager::getShader(ShaderID name)
{
	auto it = m_shaders.find(name);
	if (it == m_shaders.end())
		return nullptr;
	return &it->second;
}
} // namespace OGLR