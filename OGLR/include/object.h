#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>

namespace OGLR {

struct Vertex
{
	glm::vec3 position{};
	// TODO add functions that would return the correct offset for each data inside Vertex
	
	static constexpr size_t sizeBytes() { return sizeof(Vertex); }

	static void setBufferAttrib(unsigned int VBO);
};

class Mesh
{
public:
	Mesh(std::vector<Vertex> vertices);
	unsigned int getVertexBufferID();
	unsigned int getVertexArrayID();

	void bindVertexBuffer(int bufferType = GL_ARRAY_BUFFER);
	void bindVertexArray();

private:
	[[nodiscard("Function to generate buffer was called, but the ID of the buffer was not used")]]
	unsigned int generateVertexBuffer();
	[[nodiscard("Function to generate array was called, but the ID of the array was not used")]]
	unsigned int generateVertexArray();
	void bufferVertexData(const std::vector<Vertex>& vertices, unsigned int VBO);

	std::vector<Vertex> m_vertices{};
	unsigned int m_VBO;
	unsigned int m_VAO;
};

} // namespace OGLR