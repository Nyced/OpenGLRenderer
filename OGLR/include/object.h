#pragma once

#include "rendererEngine.h"
#include "mesh.h"
#include "shaders.h"
#include <string>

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

} // namespace OGLR