#include "include/object.h"
#include <stdexcept>
#include <algorithm>
#include <ranges>
#include <vector>

namespace OGLR
{

Mesh::Mesh(std::vector<Vertex> vertices, std::vector<int> indices)
	: m_vertices{vertices}
	, m_indices{indices}
{
	if (m_vertices.size() == 0 && m_indices.size() != 0)
		throw std::runtime_error("Tried creating an ill-defined mesh: Empty vertices data but some indices data present");

	if (m_vertices.size() != 0 && m_indices.size() == 0)
		throw std::runtime_error("Tried creating an ill-defined mesh: Empty indices data but some vertices data present");

	if (!m_indices.empty() && std::ranges::max(m_indices) >= m_vertices.size())
		throw std::runtime_error("Tried creating a ill-defined mesh: Indices out of range of vertex data present");

	if (!m_indices.empty() && std::ranges::min(m_indices) < 0)
		throw std::runtime_error("Tried creating a ill-defined mesh: Negative indices present");

	if (m_indices.size() % 3 != 0)
		throw std::runtime_error("Tried creating a ill-defined mesh: Indices ammount are not multiple of 3");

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

Mesh::Mesh(std::vector<Vertex> vertices)
	: Mesh(vertices, std::views::iota(0, static_cast<int>(vertices.size())) | std::ranges::to<std::vector>())
{ }

unsigned int Mesh::getVertexBufferID() const
{
	return m_VBO;
}

unsigned int Mesh::getVertexArrayID() const
{
	return m_VAO;
}

unsigned int Mesh::getIndexBufferID() const
{
	return m_EBO;
}

int Mesh::getNumVertices() const
{
	return m_indices.size();
}

void Mesh::bindVertexBuffer() const
{
	glBindBuffer(GL_ARRAY_BUFFER, getVertexBufferID());
}

void Mesh::bindIndicesBuffer() const
{
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, getIndexBufferID());
}

void Mesh::bindVertexArray() const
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