#include "shaderManager.h"

namespace OGLR
{
ShaderManager::ShaderManager(std::unordered_map<ShaderID, ShaderProgram> shaders)
	:m_shaders{shaders}
{ }

bool ShaderManager::addShader(ShaderID name, ShaderProgram shader)
{
	if (m_shaders.contains(name))
		return false;
	m_shaders[name] = shader;
	return true;
}
ShaderProgram* ShaderManager::getShader(ShaderID name)
{
	if (!m_shaders.contains(name))
		return nullptr;

	return &m_shaders[name];
}
} // namespace OGLR