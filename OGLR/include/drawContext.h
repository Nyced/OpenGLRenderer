#pragma once

#include "engine.h"
#include <vector>
#include <memory>


namespace OGLR
{

class DrawContext
{
public:
	DrawContext(Engine& engine);

	bool hasShader(ShaderID shader);
	bool setShader(ShaderID shader);

	void setUniform(UniformID uniform, float		value);
	void setUniform(UniformID uniform, int			value);
	void setUniform(UniformID uniform, unsigned int value);
	void setUniform(UniformID uniform, glm::vec3	value);
	void setUniform(UniformID uniform, float x, float y, float z);

	void draw(const std::vector<std::unique_ptr<ObjectI>>& objects);
	void draw(const Mesh& mesh);

private:
	Engine& m_engine;
};

} // namespace OGLR