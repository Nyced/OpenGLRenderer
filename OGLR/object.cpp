#include "include/object.h"

namespace OGLR
{

Mesh::Mesh(std::vector<Vertex> vertices)
	: m_vertices{vertices}
{
	m_VAO = generateVertexArray();
	m_VBO = generateBuffer();
	m_EBO = generateBuffer();

	bindVertexArray();
	bufferVertexData(m_vertices);
	Vertex::setBufferAttrib(m_VBO);

	bufferIndexData(m_indices);

	// Bind neccesary buffers in case someone unbound them before. Should be unnecesary but jsut in case
	bindVertexBuffer();
	bindIndicesBuffer();
}

unsigned int Mesh::getVertexBufferID()
{
	return m_VBO;
}

unsigned int Mesh::getVertexArrayID()
{
	return m_VAO;
}

unsigned int Mesh::getIndexBufferID()
{
	return m_EBO;
}

void Mesh::bindVertexBuffer()
{
	glBindBuffer(GL_ARRAY_BUFFER, getVertexBufferID());
}

void Mesh::bindIndicesBuffer()
{
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, getIndexBufferID());
}

void Mesh::bindVertexArray()
{
	glad_glBindVertexArray(getVertexArrayID());
}

unsigned int Mesh::generateBuffer()
{
	unsigned int BufferID;
	glGenBuffers(1, &BufferID);
	return BufferID;
}

unsigned int Mesh::generateVertexArray()
{
	unsigned int VAO;
	glGenVertexArrays(1, &VAO);
	return VAO;
}

void Mesh::bufferVertexData(const std::vector<Vertex>& vertices)
{
	// TODO maybe preserve state and then bind to the previous buffer by the end of the command?
	// Because as of right now each funciton will change global state
	// This can be done to each glBindBuffer call, so i wont repeat that everywehre
	bindVertexBuffer();
	glBufferData(GL_ARRAY_BUFFER, vertices.size() * Vertex::sizeBytes(), vertices.data(), GL_STATIC_DRAW);
}

void Mesh::bufferIndexData(const std::vector<int>& indices)
{
	bindIndicesBuffer();
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(int), indices.data(), GL_STATIC_DRAW);
}

void Vertex::setBufferAttrib(unsigned int VBO)
{
	glBindBuffer(GL_ARRAY_BUFFER, VBO);

	// pos
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
	glEnableVertexAttribArray(0);
}

} // namespace OGLR