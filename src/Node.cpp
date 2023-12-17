#include "Node.hpp"

#include <algorithm>

namespace plp
{

std::shared_ptr<Node> Node::create(std::shared_ptr<Node> parent)
{
	auto node = std::shared_ptr<Node>(new Node);
	if(parent)
		parent->addChild(node);
	return node;
}

std::weak_ptr<Node> Node::getParent() const
{
	return parent;
}

bool Node::addChild(std::weak_ptr<Node> const &child)
{
	std::shared_ptr<Node> shared_child = child.lock();
	if (!shared_child)
		return false;
	std::shared_ptr<Node> current = shared_from_this();

	while (!current->getParent().expired())
	{
		current = getParent().lock();
		if (current == shared_child)
		{
			std::cerr << "Error: Cyclic scene node insertion detected." << std::endl;
			return false;
		}
	}
	if (auto old_parent = shared_child->parent.lock(); old_parent)
		old_parent->removeChild(shared_child);
	shared_child->notifyGlobalUpdate();
	shared_child->parent = weak_from_this();
	children.push_back(child);
	return true;
}

bool Node::removeChild(std::shared_ptr<Node> const &child)
{
	return 0 != std::erase_if(children, [&child](std::weak_ptr<Node> &other) {
		auto sh_other = other.lock();
		return sh_other && sh_other == child;
	});
}

std::size_t Node::childrenCount() const
{
	return children.size();
}

void Node::addModel(std::shared_ptr<Model> renderable, std::uint32_t queries, Renderable::QueryData *data)
{
	objects.push_back({renderable, queries, data});
}

std::size_t Node::modelCount() const
{
	return objects.size();
}

void Node::addParticleSystem(std::shared_ptr<TransformFeedbackParticleSystem> system)
{
	systems.push_back(system);
}

void Node::setTransformations(glm::vec3 const &position, glm::quat const &rotation, glm::vec3 scaleFactor)
{
	this->position = position;
	this->rotation = rotation;
	this->scaleFactor = scaleFactor;
	notifyLocalUpdate();
}

void Node::setPosition(glm::vec3 const &position)
{
	this->position = position;
	notifyLocalUpdate();
}

void Node::move(glm::vec3 const &displacement)
{
	this->position += displacement;
	notifyLocalUpdate();
}

glm::vec3 Node::getPosition() const
{
	return position;
}

void Node::setRotation(glm::quat const &rotation)
{
	this->rotation = rotation;
	notifyLocalUpdate();
}

void Node::rotate(glm::quat const &rotation)
{
	this->rotation = rotation * this->rotation;
	notifyLocalUpdate();
}

glm::quat Node::getRotation() const
{
	return rotation;
}

void Node::setScale(glm::vec3 const &scaleFactor)
{
	this->scaleFactor = scaleFactor;
	notifyLocalUpdate();
}

void Node::scale(glm::vec3 const &scaleFactor)
{
	this->scaleFactor *= scaleFactor;
	notifyLocalUpdate();
}

glm::vec3 Node::getScale() const
{
	return scaleFactor;
}

bool Node::localTransformUpdated() const
{
	return localTransformNeedsUpdate;
}

bool Node::globalTransformUpdated() const
{
	return globalTransformNeedsUpdate;
}

glm::mat4 Node::getLocalTransformMatrix()
{
	if (!localTransformNeedsUpdate)
		return localTransform;

	const glm::mat4 mat_rotation = glm::mat4_cast(rotation);
	glm::mat4 scale_and_translate(
		glm::vec4(scaleFactor.x, 0.f, 0.f, 0.f), glm::vec4(0.f, scaleFactor.y, 0.f, 0.f), glm::vec4(0.f, 0.f, scaleFactor.z, 0.f),
		glm::vec4(position, 1.f)
	);

	localTransform = scale_and_translate * mat_rotation;
	localTransformNeedsUpdate = false;
	return localTransform;
}

glm::mat4 Node::getGlobalTransformMatrix()
{
	if (!globalTransformNeedsUpdate)
		return globalTransform;
	if (std::shared_ptr<Node> shared_parent = parent.lock(); shared_parent)
		globalTransform = shared_parent->getGlobalTransformMatrix() * getLocalTransformMatrix();
	else
		globalTransform = getLocalTransformMatrix();
	globalTransformNeedsUpdate = false;
	return globalTransform;
}

glm::mat3 Node::getInversedTransposedLocalTransformMatrix()
{
	if (inversedTransposedLocalTransformNeedsUpdate)
		inversedTransposedLocalTransform = glm::transpose(glm::inverse(glm::mat3(getLocalTransformMatrix())));
	inversedTransposedLocalTransformNeedsUpdate = false;
	return inversedTransposedLocalTransform;
}

glm::mat3 Node::getInversedTransposedGlobalTransformMatrix()
{
	if (inversedTransposedGlobalTransformNeedsUpdate)
		inversedTransposedGlobalTransform = glm::transpose(glm::inverse(glm::mat3(getGlobalTransformMatrix())));
	inversedTransposedGlobalTransformNeedsUpdate = false;
	return inversedTransposedGlobalTransform;
}

void Node::copyLocalTransform(Node const &other)
{
	position = other.position;
	rotation = other.rotation;
	scaleFactor = other.scaleFactor;
	notifyLocalUpdate();
}

void Node::copyObjects(Node const &other)
{
	objects = other.objects;
	systems = other.systems;
}

void Node::renderMeshes()
{
	glm::mat4 model = getGlobalTransformMatrix();
	glm::mat3 inversedTranformedModel = getInversedTransposedGlobalTransformMatrix();
	for (auto &obj : objects) {
		obj.renderable->render(model, inversedTranformedModel, obj.queries, obj.data);
	}
}

void Node::renderParticleSystems()
{
	for (auto &system : systems)
		system->render(getGlobalTransformMatrix(), getInversedTransposedGlobalTransformMatrix());
}

std::vector<std::weak_ptr<Node>> Node::getChildren() const
{
	return children;
}

void Node::notifyLocalUpdate()
{
	localTransformNeedsUpdate = true;
	inversedTransposedLocalTransformNeedsUpdate = true;
	notifyGlobalUpdate();
}

void Node::notifyGlobalUpdate()
{
	globalTransformNeedsUpdate = true;
	inversedTransposedGlobalTransformNeedsUpdate = true;

	for (auto const &child : children)
		if (std::shared_ptr<Node> sharedChild = child.lock(); sharedChild)
			sharedChild->notifyGlobalUpdate();
}

} // namespace plp
