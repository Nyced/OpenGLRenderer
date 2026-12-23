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

} // namespace OGLR