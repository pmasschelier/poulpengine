#include "SceneNode.hpp"

namespace plp {

void SceneNode::addChildNode(std::shared_ptr<SceneNode> const& child)
{
	child->parent = this;
	children.insert(child);
}

std::size_t SceneNode::childrenCount() const
{
	return children.size();
}

void SceneNode::addModel(std::shared_ptr<Renderable> renderable, std::uint32_t queries, Renderable::QueryData* data)
{
	objects.push_back({ renderable, queries, data });
}

std::size_t SceneNode::modelCount() const
{
	return objects.size();
}

void SceneNode::addParticleSystem(std::shared_ptr<TransformFeedbackParticleSystem> system)
{
	systems.push_back(system);
}

void SceneNode::setTransformations(glm::vec3 const &position, glm::quat const &rotation, glm::vec3 scaleFactor)
{
	this->position = position;
	this->rotation = rotation;
	this->scaleFactor = scaleFactor;
	transformMatrixNeedUpdate = true;
}

void SceneNode::setPosition(glm::vec3 const& position)
{
	this->position = position;
	transformMatrixNeedUpdate = true;
}

void SceneNode::move(glm::vec3 const& displacement)
{
	this->position += displacement;
	transformMatrixNeedUpdate = true;
}

glm::vec3 SceneNode::getPosition() const
{
	return position;
}

void SceneNode::setRotation(glm::quat const& rotation)
{
	this->rotation = rotation;
	transformMatrixNeedUpdate = true;
}

void SceneNode::rotate(glm::quat const& rotation)
{
	this->rotation = rotation * this->rotation;
	transformMatrixNeedUpdate = true;
}

glm::quat SceneNode::getRotation() const
{
	return rotation;
}

void SceneNode::setScale(glm::vec3 const& scaleFactor)
{
	this->scaleFactor = scaleFactor;
	transformMatrixNeedUpdate = true;
}

void SceneNode::scale(glm::vec3 const& scaleFactor)
{
	this->scaleFactor *= scaleFactor;
	transformMatrixNeedUpdate = true;
}

glm::vec3 SceneNode::getScale() const
{
	return scaleFactor;
}

glm::mat4 SceneNode::getLocalTransformMatrix() {
	if(!transformMatrixNeedUpdate) 
		return localTransform;
	const glm::mat4 mat_position = glm::translate(glm::mat4(1.f), position);
	const glm::mat4 mat_rotation = glm::mat4_cast(rotation);
	const glm::mat4 mat_scale = glm::scale(glm::mat4(1.f), scaleFactor);
	localTransform = mat_position * mat_rotation * mat_scale;
	inversedTransposedLocalTransform = glm::mat3(glm::transpose(glm::inverse(localTransform)));
	transformMatrixNeedUpdate = false;
	return localTransform;
}

glm::mat4 SceneNode::getGlobalTransformMatrix()
{
	if(!transformMatrixNeedUpdate)
		return globalTransform;
	if(!parent)
		globalTransform = getLocalTransformMatrix();
	else
		globalTransform = parent->getGlobalTransformMatrix() * getLocalTransformMatrix();
	inversedTransposedGlobalTransform = glm::mat3(glm::transpose(glm::inverse(globalTransform)));
	return globalTransform;
}

glm::mat3 SceneNode::getInversedTransposedLocalTransformMatrix()
{
	if(transformMatrixNeedUpdate)
		getLocalTransformMatrix();
	return inversedTransposedLocalTransform;
}

glm::mat3 SceneNode::getInversedTransposedGlobalTransformMatrix()
{

	if(!transformMatrixNeedUpdate)
		getGlobalTransformMatrix();
	return inversedTransposedGlobalTransform;
}

void SceneNode::renderMeshes()
{
	for(auto& obj: objects)
		obj.renderable->render(getGlobalTransformMatrix(), getInversedTransposedGlobalTransformMatrix(), obj.queries, obj.data);
}

void SceneNode::renderParticleSystems()
{
	for(auto& system: systems)
		system->render(getGlobalTransformMatrix(), getInversedTransposedGlobalTransformMatrix());
}

}