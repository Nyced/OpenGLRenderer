#pragma once
#include "glad/glad.h"
#include "GLFWWindow.h"
#include "mesh.h"
#include "shaders.h"
#include "renderer.h"
#include "object.h"
#include "shaderManager.h"

namespace OGLR {

class DrawContext;

struct CreateEngineInfo
{
	ShaderID baseShader{};
	CreateRendererInfo createRenderInfo;
	CreateWindowInfo createWindowInfo;
	Color clearColor{};
};

class Engine
{
public:
	Engine(CreateEngineInfo createInfo);

	Window& getWindow();
	Renderer& getRenderer();


	DrawContext getContext();

	void drawObjects(const std::vector<std::unique_ptr<ObjectI>>& objects);
	void drawScene(const Scene& scene);
	void drawFrameOnScreen(const Scene& scene);

	void drawMesh(const Mesh& mesh);


	void setClearColor(Color color);
	void clearFrameWithColor();

	bool hasShader(ShaderID shader);
	bool setShader(ShaderID shader);
	void setUniform(UniformID uniform, float		value);
	void setUniform(UniformID uniform, int			value);
	void setUniform(UniformID uniform, unsigned int value);
	void setUniform(UniformID uniform, glm::vec3	value);
	void setUniform(UniformID uniform, float x, float y, float z);
	bool addShader(ShaderID ID, ShaderProgram&& shader);
private:
	void setShaderUniformsBasicData();
	Window m_targetWindow;
	ShaderManager m_shaderManager;
	Renderer m_renderer;
	ShaderID m_baseShaderID;
	// TODO add other things alongside renderer that could be used alongside for rendering
	// Like for example a shader manager
};

} // namespace OGLR