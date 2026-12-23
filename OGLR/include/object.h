#pragma once

#include "rendererEngine.h"
#include "mesh.h"
#include "shaders.h"
#include <string>
#include <memory>

namespace OGLR
{

class ObjectI
{
	using ObjectType = std::string;
	using ShaderID = std::string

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
	std::vector<std::unique_ptr<T*>> getObjects() const;
};

} // namespace OGLR