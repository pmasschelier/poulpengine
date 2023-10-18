#ifndef SCENENODE_HPP
#define SCENENODE_HPP

#include <glm/glm.hpp>
#include <glm/gtx/quaternion.hpp>

#include <memory>
#include <set>

namespace plp {

class SceneNode
{

public:

	void addChild(std::shared_ptr<SceneNode> const& child);
	std::size_t childrenCount() const;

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

protected:

	std::set<std::shared_ptr<SceneNode>> children;
	SceneNode* parent = nullptr;

	bool transformMatrixNeedUpdate = true;

	glm::vec3 position = glm::vec3(0.f);
	glm::quat rotation = glm::quat(1.f, 0.f, 0.f, 0.f);
	glm::vec3 scaleFactor = glm::vec3(1.f);

private:

	glm::mat4 localTransform;
	glm::mat4 globalTransform;

	glm::mat3 inversedTransposedLocalTransform;
	glm::mat3 inversedTransposedGlobalTransform;

};

}


#endif