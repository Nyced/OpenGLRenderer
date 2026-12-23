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
public:
	virtual ~ObjectI() = default;
	virtual void draw(const Renderer& renderer) const = 0;
	virtual std::string getName() const = 0;
	virtual std::string getShaderName() const = 0;
};

class Scene
{
public:
	Scene();

	const std::vector<std::unique_ptr<ObjectI>> getObjects() const;
};

} // namespace OGLR