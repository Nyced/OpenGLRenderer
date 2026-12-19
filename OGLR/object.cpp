#include "include/object.h"

OGLR::Mesh::Mesh(std::vector<Vertex> vertices)
	: m_vertices{vertices}
{
	m_VBO = generateVertexBuffer();
	bufferVertexData(m_vertices, m_VBO);
}

unsigned int OGLR::Mesh::generateVertexBuffer()
{
	unsigned int VBO;
	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	return VBO;
}

void OGLR::Mesh::bufferVertexData(const std::vector<Vertex>& vertices, unsigned int VBO)
{
	glBufferData(GL_ARRAY_BUFFER, vertices.size() * OGLR::Vertex::sizeBytes(), vertices.data(), GL_STATIC_DRAW);
}
