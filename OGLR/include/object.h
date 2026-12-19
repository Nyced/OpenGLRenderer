#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>

namespace OGLR {

struct Vertex
{
	glm::vec3 position{};
	// TODO add functions that would return the correct offset for each data inside Vertex
	
	static constexpr size_t sizeBytes() { return sizeof(Vertex); }

	static void setBufferAttrib(unsigned int VBO)
	{
		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		
		// pos
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
		glEnableVertexAttribArray(0);

		glBindBuffer(GL_ARRAY_BUFFER, 0);
	}
};

class Mesh
{
public:
	Mesh(std::vector<Vertex> vertices);

private:
	[[nodiscard("Function to generate buffer was called, but the ID of the buffer was not used")]]
	unsigned int generateVertexBuffer();
	void bufferVertexData(const std::vector<Vertex>& vertices, unsigned int VBO);

	std::vector<Vertex> m_vertices{};
	unsigned int m_VBO;
};

} // namespace OGLR