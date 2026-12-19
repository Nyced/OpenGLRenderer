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

unsigned int OGLR::Shader::createCompiledShader(int type, const std::string& source) const
{
	unsigned int ID{ glCreateShader(GL_VERTEX_SHADER) };
	const GLchar* srcC = source.c_str();

	glShaderSource(ID, 1, &srcC, NULL);
	glCompileShader(ID);

	return ID;
}

OGLR::VertexShader::VertexShader(std::filesystem::path path)
	: Shader{ path }
{
	m_ID = createCompiledShader(GL_VERTEX_SHADER, m_shaderCode.getData());
}

OGLR::FragmentShader::FragmentShader(std::filesystem::path path)
	: Shader{ path }
{
	m_ID = createCompiledShader(GL_FRAGMENT_SHADER, m_shaderCode.getData());
}
