#include "shaders.h"
#include <glad/glad.h>
#include <fstream>

namespace OGLR
{

ShaderFile::ShaderFile(std::filesystem::path path)
{
	std::ifstream fileStream{ path, std::ios::binary };
	if (!fileStream)
		throw std::runtime_error("Could not open shader code file!");

	const auto size = std::filesystem::file_size(path);

	std::string data(size, '\0');

	fileStream.read(data.data(), size);

	m_data = std::move(data);
}

const std::string& ShaderFile::getData() const
{
	return m_data;
}

unsigned int Shader::getID() const
{
	return m_ID;
}

Shader::Shader(std::filesystem::path path)
	:m_shaderCode{path}
{ }

Shader::~Shader()
{
	glDeleteShader(m_ID);
}

unsigned int Shader::createCompiledShader(int type, const std::string& source)
{
	unsigned int ID{ glCreateShader(type) };
	const GLchar* srcC = source.c_str();

	glShaderSource(ID, 1, &srcC, NULL);
	glCompileShader(ID);

	int success;
	char infoLog[512];
	glGetShaderiv(ID, GL_COMPILE_STATUS, &success);

	if (!success)
	{
		glGetShaderInfoLog(ID, 512, NULL, infoLog);
		glDeleteShader(ID);

		std::string errorMessage{ std::format(
			"Shader compilation failed\n"
			"Type:\t{}\n"
			"Error:\t{}\n"
		, type, infoLog)};
		throw std::runtime_error(errorMessage);
	}
	return ID;
}

VertexShader::VertexShader(std::filesystem::path path)
	: Shader{ path }
{
	m_ID = Shader::createCompiledShader(GL_VERTEX_SHADER, m_shaderCode.getData());
}

FragmentShader::FragmentShader(std::filesystem::path path)
	: Shader{ path }
{
	m_ID = Shader::createCompiledShader(GL_FRAGMENT_SHADER, m_shaderCode.getData());
}

ShaderProgram::ShaderProgram(const VertexShader& vertexShader, const FragmentShader& fragmentShader)
	:m_ID{ShaderProgram::createCompiledProgram(vertexShader, fragmentShader)}
{ }

unsigned int ShaderProgram::getID() const
{
	return m_ID;
}

void ShaderProgram::use()
{
	glUseProgram(getID());
}

void ShaderProgram::unbindAllShaders()
{
	glUseProgram(0);
}

bool ShaderProgram::hasUniform(UniformID uniform)
{
	use();
	return getUniformLocation(uniform) != -1;
}

void ShaderProgram::setUniform(UniformID uniform, float value)
{
	use();
	glUniform1f(getUniformLocation(uniform), value);
}

void ShaderProgram::setUniform(UniformID uniform, int value)
{
	use();
	glUniform1i(getUniformLocation(uniform), value);
}
void ShaderProgram::setUniform(UniformID uniform, unsigned int value)
{
	use();
	glUniform1ui(getUniformLocation(uniform), value);
}

void ShaderProgram::setUniform(UniformID uniform, glm::vec3 value)
{
	use();
	glUniform3f(getUniformLocation(uniform), value.x, value.y, value.z);
}

void ShaderProgram::setUniform(UniformID uniform, float x, float y, float z)
{
	setUniform(uniform, glm::vec3(x, y, z));
}

int ShaderProgram::getUniformLocation(UniformID uniform)
{
	use();
	return glGetUniformLocation(getID(), uniform.c_str());
}

unsigned int ShaderProgram::createCompiledProgram(const VertexShader& vertexShader, const FragmentShader& fragmentShader)
{
	unsigned int ID{ glCreateProgram() };
	glAttachShader(ID, vertexShader.getID());
	glAttachShader(ID, fragmentShader.getID());
	glLinkProgram(ID);
	
	// TODO add success check

	return ID;
}

} // namespace OGLR