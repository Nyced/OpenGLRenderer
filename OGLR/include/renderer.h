#pragma once
#include "glad/glad.h"
#include "GLFWWindow.h"
#include "mesh.h"
#include "shaders.h"

namespace OGLR {

using Color = glm::vec4;

// returns true on successfull glad load and false on fail
bool initGlad();

struct CreateRendererInfo
{
	int viewportWidth{};
	int viewportHeight{};
	ShaderProgram& shader;
};

class Renderer
{
public:
	Renderer(CreateRendererInfo createInfo);
	WindowSizeCallback getWindowSizeCallback();
	void drawMesh(const Mesh& mesh) const;

	void setClearColor(Color color);
	void clearWithColor();
	void setShader(ShaderProgram& shader);
	ShaderProgram& getShader() const;
private:

	// right now this is setting a global state of all glad
	// TODO possibly make it so that each renderer stores its own viewport dimensions vector
	// and sets it whenever it wants to do so. But would it really be an issue? We see later ig
	void setViewportDimensions(int width, int height);

	ShaderProgram& m_shader;
};

} // namespace OGLR