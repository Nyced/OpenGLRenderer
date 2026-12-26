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

	template <typename T>
	bool setUniform(ShaderID shader, UniformID uniform, const T& value);
	template <typename T>
	bool setUniform(UniformID uniform, const T& value);

	void draw(const std::vector<std::unique_ptr<ObjectI>>& objects);
	void draw(const Mesh& mesh);

private:
	Engine& m_engine;
};

template<typename T>
bool DrawContext::setUniform(ShaderID shader, UniformID uniform, const T& value)
{
	// TODO implement me
	return false;
}

template<typename T>
bool DrawContext::setUniform(UniformID uniform, const T& value)
{
	// TODO implement me
	return false;
}

} // namespace OGLR