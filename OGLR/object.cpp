#include "object.h"

namespace OGLR
{
Scene::Scene(std::vector<std::unique_ptr<ObjectI>>&& objects, std::string name)
	: m_objects {std::move(objects)}
	, m_name {name}
{ }

Scene::Scene(std::string name)
	: Scene{ {}, name }
{ }

const std::vector<std::unique_ptr<ObjectI>>& Scene::getAllObjects() const
{
	return m_objects;
}
bool Scene::removeObject(const ObjectI* targetObject)
{
	auto targetFinder{
		[targetObject](const auto& ptr) {
		return ptr.get() == targetObject;
		}
	};
	return std::erase_if(m_objects, targetFinder) > 0;
}
void Scene::draw(const Renderer& renderer) const
{
	for (const auto& childObject : m_objects)
	{
		childObject.get()->draw(renderer);
	}
}
const std::string& Scene::getName() const
{
	return m_name;
}
std::optional<ShaderID> Scene::getShaderNeeded() const
{
	return std::nullopt; // Scenes explicitly cannot set shaders. Check header for why
}

// ==== Basic objects implementations ====

Entity::Entity(Mesh mesh, std::string name = "Mesh", glm::vec3 pos, glm::quat rot, std::optional<ShaderID> shaderNeeded)
	: m_mesh{mesh}
	, m_name{name}
	, m_position{pos}
	, m_rotation{rot}
	, m_shaderNeeded{shaderNeeded}
{
}

void Entity::draw(const Renderer& renderer) const
{
	renderer.drawMesh(m_mesh);
	// TODO add renderer funcitons to draw mesh in proper position. RN it jsut draws mesh in the middle of a screen
}

const std::string& Entity::getName() const
{
	return m_name;
}

std::optional<ShaderID> Entity::getShaderNeeded() const
{
	return m_shaderNeeded;
}

} // namespace OGLR