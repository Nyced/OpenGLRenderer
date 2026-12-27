#pragma once
#include "shaders.h"
#include <unordered_map>

namespace OGLR
{

struct CreateShaderManagerInfo
{
	std::unordered_map<ShaderID, ShaderProgram> shaders;
};

class ShaderManager
{
public:
	ShaderManager(CreateShaderManagerInfo info);

	bool addShader(ShaderID name, ShaderProgram&& shader);
	ShaderProgram* getShader(ShaderID name);
private:
	std::unordered_map<ShaderID, ShaderProgram> m_shaders;
};

} // namespace OGLR