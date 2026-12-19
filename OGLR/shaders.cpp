#include "shaders.h"

OGLR::shaderFile::shaderFile(std::filesystem::path path)
{
	std::ifstream fileStream{ path, std::ios::binary };
	if (!fileStream)
		throw std::runtime_error("Could not open shader code file!");

	const auto size = std::filesystem::file_size(path);

	std::string data(size, '\0');

	fileStream.read(data.data(), size);

	m_data = std::move(data);
}

const std::string& OGLR::shaderFile::getData() const
{
	return m_data;
}
