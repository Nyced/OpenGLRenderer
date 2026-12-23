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

} // namespace OGLR