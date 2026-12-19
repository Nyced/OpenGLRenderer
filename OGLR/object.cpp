#include "include/object.h"

OGLR::Mesh::Mesh(std::vector<Vertex> vertices)
	: m_vertices{vertices}
{
	m_VAO = generateVertexArray();
	m_VBO = generateVertexBuffer();
	bindVertexArray();
	bufferVertexData(m_vertices, m_VBO);
	OGLR::Vertex::setBufferAttrib(m_VBO);
	bindVertexBuffer();
}

unsigned int OGLR::Mesh::getVertexBufferID()
{
	return m_VBO;
}

unsigned int OGLR::Mesh::getVertexArrayID()
{
	return m_VAO;
}

void OGLR::Mesh::bindVertexBuffer(int bufferType)
{
	glBindBuffer(bufferType, m_VBO);
}

void OGLR::Mesh::bindVertexArray()
{
	glad_glBindVertexArray(m_VAO);
}

unsigned int OGLR::Mesh::generateVertexBuffer()
{
	unsigned int VBO;
	glGenBuffers(1, &VBO);
	return VBO;
}

unsigned int OGLR::Mesh::generateVertexArray()
{
	unsigned int VAO;
	glGenVertexArrays(1, &VAO);
	return VAO;
}

void OGLR::Mesh::bufferVertexData(const std::vector<Vertex>& vertices, unsigned int VBO)
{
	// TODO maybe preserve state and then bind to the previous buffer by the end of the command?
	// Because as of right now each funciton will change global state
	// This can be done to each glBindBuffer call, so i wont repeat that everywehre
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, vertices.size() * OGLR::Vertex::sizeBytes(), vertices.data(), GL_STATIC_DRAW);
	glBindBuffer(GL_ARRAY_BUFFER, 0); // I hate global state machines
	// I would rather change global state to 0, in case i forget to set global state somewhere down the line
	// it will break lodly rather than change stuff in unexpected ways
}

void OGLR::Vertex::setBufferAttrib(unsigned int VBO)
{
	glBindBuffer(GL_ARRAY_BUFFER, VBO);

	// pos
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
	glEnableVertexAttribArray(0);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
}
