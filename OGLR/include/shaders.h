#pragma once
#include <glad/glad.h>
#include <iostream>
#include <fstream>
#include <filesystem>

namespace OGLR
{

class shaderFile {
public:
	shaderFile(std::filesystem::path path);
	const std::string& getData() const;

private:
	std::string m_data{};
};

class vertexShader {

};

class fragmentShader {

};

}