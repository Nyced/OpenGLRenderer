#pragma once
#include <filesystem>
#include <glm/glm.hpp>

namespace OGLR
{

using ShaderID = std::string;
using UniformID = std::string;

class ShaderFile {
public:
	ShaderFile(std::filesystem::path path);
	const std::string& getData() const;

private:
	std::string m_data{};
};

// TODO prevent copying of shaders alltogether. Only moving. God i hate OpenGL and its IDs and states
class Shader {
public:
	unsigned int getID() const;
protected:
	Shader(std::filesystem::path path);
	~Shader();

	[[nodiscard("Function to generate shader was called, but the ID of the shader was not used")]]
	static unsigned int createCompiledShader(int type, const std::string& source);

	ShaderFile m_shaderCode;
	unsigned int m_ID{};
};

class VertexShader : public Shader {
public:
	VertexShader(std::filesystem::path path);

private:

};

class FragmentShader : public Shader {
public:
	FragmentShader(std::filesystem::path path);

private:

};

class ShaderProgram {
public:
	ShaderProgram(const VertexShader& vertexShader, const FragmentShader& fragmentShader);
	unsigned int getID() const;

	void use();
	static void unbindAllShaders();

	bool hasUniform(UniformID uniform);
	void setUniform(UniformID uniform, float		value);
	void setUniform(UniformID uniform, int			value);
	void setUniform(UniformID uniform, unsigned int	value);
	void setUniform(UniformID uniform, glm::vec3	value);
	void setUniform(UniformID uniform, float x, float y, float z);
private:
	int getUniformLocation(UniformID uniform);
	[[nodiscard("Function to generate shader program was called, but the ID of the shader program was not used")]]
	static unsigned int createCompiledProgram(const VertexShader& vertexShader, const FragmentShader& fragmentShader);
	unsigned int m_ID{};
};

} // namespace OGLR