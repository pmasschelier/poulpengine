#ifndef NODE_HPP
#define NODE_HPP

#include <glm/glm.hpp>
#include <glm/gtx/quaternion.hpp>

#include <memory>
#include <mutex>
#include <set>
#include <string>

#include <Renderable.hpp>
#include <TransformFeedbackParticleSystem.hpp>

namespace plp {

class Node : public std::enable_shared_from_this<Node>
{

public:

	struct ModelData {
		std::shared_ptr<Model> renderable;
		std::uint32_t queries;
		Renderable::QueryData* data;
	};

	struct RenderInstance {
		std::shared_ptr<InstancedModel> model;
		unsigned int instanceId;
	};

protected:

	Node() = default;

public:

	static std::shared_ptr<Node> create(std::shared_ptr<Node> parent = nullptr);

	virtual ~Node() = default;

	Node(Node const&) = delete;
	Node& operator=(Node const&) = delete;

	std::weak_ptr<Node> getParent() const;

	bool addChild(std::weak_ptr<Node> const& child);
	
	bool removeChild(std::shared_ptr<Node> const& child);
	
	std::size_t childrenCount() const;

	void addModel(std::shared_ptr<Model> renderable, std::uint32_t queries = 0, Renderable::QueryData* data = nullptr);

	//void addModel(std::shared_ptr<InstancedModel> instancedModel, unsigned int instanceId);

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

	bool localTransformUpdated() const;
	bool globalTransformUpdated() const;

	glm::mat4 getLocalTransformMatrix();
	glm::mat4 getGlobalTransformMatrix();

	glm::mat3 getInversedTransposedLocalTransformMatrix();
	glm::mat3 getInversedTransposedGlobalTransformMatrix();

	void copyLocalTransform(Node const& other);
	void copyObjects(Node const& other);

	void renderMeshes();
	void renderParticleSystems();

	std::vector<std::weak_ptr<Node>> getChildren() const;

protected:

	virtual void notifyLocalUpdate();
	virtual void notifyGlobalUpdate();

	std::weak_ptr<Node> parent;
	std::vector<std::weak_ptr<Node>> children;

	std::vector<ModelData> objects;
	Collection<TransformFeedbackParticleSystem> systems;
	std::vector<RenderInstance> instancedModels;

	glm::vec3 position = glm::vec3(0.f);
	glm::quat rotation = glm::quat(1.f, 0.f, 0.f, 0.f);
	glm::vec3 scaleFactor = glm::vec3(1.f);

private:

	bool updateCachedData = true;

	bool localTransformNeedsUpdate = true;
	bool globalTransformNeedsUpdate = true;

	glm::mat4 localTransform;
	glm::mat4 globalTransform;

	bool inversedTransposedLocalTransformNeedsUpdate = true;
	bool inversedTransposedGlobalTransformNeedsUpdate = true;

	glm::mat3 inversedTransposedLocalTransform;
	glm::mat3 inversedTransposedGlobalTransform;

};

}

#endif
