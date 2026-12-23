#pragma once

#include "rendererEngine.h"
#include "mesh.h"
#include "shaders.h"
#include <string>
#include <memory>
#include <vector>
#include <optional>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/quaternion.hpp>

namespace OGLR
{

using ShaderID = std::string;

class ObjectI
{
public:
	virtual ~ObjectI() = default;
	virtual void draw(const Renderer& renderer) const = 0;
	virtual const std::string& getName() const = 0;
	virtual std::optional<ShaderID> getShaderNeeded() const = 0;
};

class Scene : public ObjectI
{
public:
	Scene(std::vector<std::unique_ptr<ObjectI>>&& objects, std::string name = "Scene");
	Scene(std::string name = "Scene");

	const std::vector<std::unique_ptr<ObjectI>>& getAllObjects() const;

	template<typename T>
	std::vector<T*> getObjects() const;

	template<typename T, typename... Args>
	T* createObject(Args&&... args);

	template<typename T>
	T* addObject(std::unique_ptr<T>&& ptr);

	bool removeObject(const ObjectI* targetObject);

	void draw(const Renderer& renderer) const override; // TODO just draw everything inside it
	const std::string& getName() const override;
	std::optional<ShaderID> getShaderNeeded() const override; // TODO return no shader. 
	// Scenes cant set their shaders because doing so wouldnt affect anyhing drawn since they would overrite its choise.
	// I guess you could implement it by making scene override shader of each children. Thats not unreasonable

private:
	std::vector<std::unique_ptr<ObjectI>> m_objects{};
	std::string m_name{};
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

template<typename T, typename ...Args>
T* Scene::createObject(Args && ...args)
{
	auto ptr = std::make_unique<T>(std::forward<Args>(args)...);
	T* rawPtr = ptr.get();
	m_objects.push_back(std::move(ptr));
	return rawPtr;
}

template<typename T>
T* Scene::addObject(std::unique_ptr<T>&& ptr)
{
	T* rawPtr = ptr.get();
	m_objects.push_back(std::move(ptr));
	return rawPtr;
}

// ==== Basic objects implementations ====

class Entity : public ObjectI
{
public:
	Entity(Mesh mesh, std::string name = "Mesh", glm::vec3 pos = glm::vec3(0.0f, 0.0f, 0.0f), glm::quat rot = glm::quat(1.0f, 0.0f, 0.0f, 0.0f),
		std::optional<ShaderID> shaderNeeded = std::nullopt);

	void draw(const Renderer& renderer) const override;
	const std::string& getName() const override;
	std::optional<ShaderID> getShaderNeeded() const override;
private:
	std::string m_name{};
	Mesh m_mesh;
	glm::vec3 m_position{};
	glm::quat m_rotation{};
	std::optional<ShaderID> m_shaderNeeded{};
};

} // namespace OGLR