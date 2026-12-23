#pragma once

#include "rendererEngine.h"
#include "mesh.h"
#include "shaders.h"
#include <string>
#include <memory>
#include <vector>
#include <map>

namespace OGLR
{

using ObjectType = std::string;
using ShaderID = std::string;

class ObjectI
{
public:
	virtual ~ObjectI() = default;
	virtual void draw(const Renderer& renderer) const = 0;
	virtual const std::string& getName() const = 0;
	virtual const ShaderID& getShaderNeeded() const = 0;
	virtual const ObjectType& getType() const = 0;
};

class Scene
{
public:
	Scene();

	const std::vector<std::unique_ptr<ObjectI>>& getAllObjects() const;

	template<typename T>
	std::vector<T*> getObjects() const;

private:
	std::vector<std::unique_ptr<ObjectI>> m_objects{};
};

template<typename T>
std::vector<T*> Scene::getObjects() const
{
	std::vector<T*> objects;
	for (const auto& object : m_objects)
	{
		if (auto* casted = dynamic_cast<T*>(object.get()))
			objects.push_back(casted);
	}
	return objects;
}

} // namespace OGLR