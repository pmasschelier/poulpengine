#ifndef SCENENODE_HPP
#define SCENENODE_HPP

#include <glm/glm.hpp>
#include <glm/gtx/quaternion.hpp>

#include <memory>
#include <set>
#include <string>

#include <Renderable.hpp>
#include <TransformFeedbackParticleSystem.hpp>

namespace plp {

class SceneNode
{

public:

	struct TransformData {
		glm::mat4 model;
		glm::mat3 inversedTransposedModel;
	};

	struct RenderObject {
		std::shared_ptr<Renderable> renderable;
		std::uint32_t queries;
		Renderable::QueryData* data;
	};

	struct RenderInstance {
		std::shared_ptr<InstancedModel<TransformData>> model;
		unsigned int instanceId;
	};

	SceneNode(std::string const& name) : name(name) {}

	virtual ~SceneNode() = default;

	SceneNode(SceneNode const&) = delete;
	SceneNode& operator=(SceneNode const&) = delete;

	std::string getName() const;

	SceneNode* getParent() const;

	void addChild(std::shared_ptr<SceneNode> const& child);
	std::size_t childrenCount() const;

	void addModel(std::shared_ptr<Renderable> renderable, std::uint32_t queries = 0, Renderable::QueryData* data = nullptr);

	void addModel(std::shared_ptr<InstancedModel<TransformData>> instancedModel, unsigned int instanceId);

	std::size_t modelCount() const;

	void addParticleSystem(std::shared_ptr<TransformFeedbackParticleSystem> system);

	void setTransformations(glm::vec3 const& position, glm::quat const& rotation, glm::vec3 scaleFactor);

	void setPosition(glm::vec3 const& position);
	void move(glm::vec3 const& displacement);
	glm::vec3 getPosition() const;

	void setRotation(glm::quat const& rotation);
	void rotate(glm::quat const& rotation);
	glm::quat getRotation() const;

	void setScale(glm::vec3 const& scaleFactor);
	void scale(glm::vec3 const& scaleFactor);
	glm::vec3 getScale() const;

	glm::mat4 getLocalTransformMatrix();
	glm::mat4 getGlobalTransformMatrix();

	glm::mat3 getInversedTransposedLocalTransformMatrix();
	glm::mat3 getInversedTransposedGlobalTransformMatrix();

	void copyLocalTransform(SceneNode const& other);
	void copyObjects(SceneNode const& other);

	void renderMeshes();
	void renderParticleSystems();

	std::set<std::shared_ptr<SceneNode>> const& getChildren() const;

protected:

	void notifyUpdate();

	std::set<std::shared_ptr<SceneNode>> children;
	std::vector<RenderObject> objects;
	Collection<TransformFeedbackParticleSystem> systems;
	std::vector<RenderInstance> instancedModels;
	SceneNode* parent = nullptr;

	bool transformMatrixNeedUpdate = true;

	glm::vec3 position = glm::vec3(0.f);
	glm::quat rotation = glm::quat(1.f, 0.f, 0.f, 0.f);
	glm::vec3 scaleFactor = glm::vec3(1.f);

private:

	std::string name;

	glm::mat4 localTransform;
	glm::mat4 globalTransform;

	glm::mat3 inversedTransposedLocalTransform;
	glm::mat3 inversedTransposedGlobalTransform;

};

}

#endif