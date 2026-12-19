#pragma once
#include <glad/glad.h>
#include <iostream>
#include <fstream>
#include <filesystem>

namespace OGLR
{

class ShaderFile {
public:
	ShaderFile(std::filesystem::path path);
	const std::string& getData() const;

private:
	std::string m_data{};
};

class Shader {
public:
	unsigned int getID() const;
protected:
	Shader(std::filesystem::path path);
	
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
	// TODO delete shader objects (and their contents properly!) after creating the shader program
	unsigned int getID() const;
private:
	[[nodiscard("Function to generate shader program was called, but the ID of the shader program was not used")]]
	static unsigned int createCompiledProgram(const VertexShader& vertexShader, const FragmentShader& fragmentShader);
	unsigned int m_ID{};
};

}