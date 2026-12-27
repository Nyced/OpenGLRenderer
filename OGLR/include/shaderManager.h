#pragma once
#include "shaders.h"
#include <unordered_map>

namespace OGLR
{

class ShaderManager
{
	ShaderManager(std::unordered_map<ShaderID, ShaderProgram> shaders);

	bool addShader(ShaderID name, ShaderProgram shader);
	ShaderProgram* getShader(ShaderID name);
private:
	std::unordered_map<ShaderID, ShaderProgram> m_shaders;
};

} // namespace OGLR