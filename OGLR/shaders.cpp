#include "shaders.h"

OGLR::ShaderFile::ShaderFile(std::filesystem::path path)
{
	std::ifstream fileStream{ path, std::ios::binary };
	if (!fileStream)
		throw std::runtime_error("Could not open shader code file!");

	const auto size = std::filesystem::file_size(path);

	std::string data(size, '\0');

	fileStream.read(data.data(), size);

	m_data = std::move(data);
}

const std::string& OGLR::ShaderFile::getData() const
{
	return m_data;
}

unsigned int OGLR::Shader::getID() const
{
	return m_ID;
}

OGLR::Shader::Shader(std::filesystem::path path)
	:m_shaderCode{path}
{ }

OGLR::Shader::~Shader()
{
	glDeleteShader(m_ID);
}

unsigned int OGLR::Shader::createCompiledShader(int type, const std::string& source)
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

OGLR::VertexShader::VertexShader(std::filesystem::path path)
	: Shader{ path }
{
	m_ID = OGLR::Shader::createCompiledShader(GL_VERTEX_SHADER, m_shaderCode.getData());
}

OGLR::FragmentShader::FragmentShader(std::filesystem::path path)
	: Shader{ path }
{
	m_ID = OGLR::Shader::createCompiledShader(GL_FRAGMENT_SHADER, m_shaderCode.getData());
}

OGLR::ShaderProgram::ShaderProgram(const VertexShader& vertexShader, const FragmentShader& fragmentShader)
	:m_ID{OGLR::ShaderProgram::createCompiledProgram(vertexShader, fragmentShader)}
{ }

unsigned int OGLR::ShaderProgram::getID() const
{
	return m_ID;
}

unsigned int OGLR::ShaderProgram::createCompiledProgram(const VertexShader& vertexShader, const FragmentShader& fragmentShader)
{
	unsigned int ID{ glCreateProgram() };
	glAttachShader(ID, vertexShader.getID());
	glAttachShader(ID, fragmentShader.getID());
	glLinkProgram(ID);
	
	// TODO add success check

	return ID;
}