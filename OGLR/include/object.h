#pragma once
#include <glm/glm.hpp>

namespace OGLR {

struct Vertex
{
	glm::vec3 position{};
};

class Mesh
{
public:
	Mesh(std::vector<Vertex> vertices);

private:
	std::vector<Vertex> m_vertices{};
};

} // namespace OGLR