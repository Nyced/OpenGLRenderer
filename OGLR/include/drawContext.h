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

	bool setShader(ShaderID shader);
	bool setUniform(UniformID uniform, float		value);
	bool setUniform(UniformID uniform, int			value);
	bool setUniform(UniformID uniform, unsigned int value);
	bool setUniform(UniformID uniform, glm::vec3	value);
	bool setUniform(UniformID uniform, float x, float y, float z);

	void draw(const std::vector<std::unique_ptr<ObjectI>>& objects);
	void draw(const Mesh& mesh);

private:
	Engine& m_engine;
};

} // namespace OGLR