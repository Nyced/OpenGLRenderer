#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>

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
	Mesh(std::vector<Vertex> vertices, std::vector<int> indices);
	Mesh(std::vector<Vertex> vertices);
	unsigned int getVertexBufferID() const;
	unsigned int getVertexArrayID() const;
	unsigned int getIndexBufferID() const;

	int getNumVertices() const;

	void bindVertexArray() const;
	void bindVertexBuffer() const;
	void bindIndicesBuffer() const;

private:
	[[nodiscard("Function to generate buffer was called, but the ID of the buffer was not used")]]
	unsigned int generateBuffer();
	[[nodiscard("Function to generate array was called, but the ID of the array was not used")]]
	unsigned int generateVertexArray();
	void bufferVertexData(const std::vector<Vertex>& vertices);
	void bufferIndexData(const std::vector<int>& indices);

	std::vector<Vertex> m_vertices{};
	std::vector<int> m_indices{};
	unsigned int m_VAO;
	unsigned int m_VBO;
	unsigned int m_EBO;
};

} // namespace OGLR