#include "SceneNode.hpp"
#include "TransformBuffer.hpp"
#include "NameGenerator.hpp"

#include <iostream>

namespace plp
{

SceneNode::SceneNode(std::string const& name, TransformBuffer& buffer, std::uint32_t transformId) :
	name(name),
	transformId(transformId),
	buffer(buffer)
	{}


std::shared_ptr<SceneNode> SceneNode::create(std::string const& name, TransformBuffer& buffer, std::shared_ptr<Node> parent)
{
	auto node = std::shared_ptr<SceneNode>(new SceneNode(name, buffer, buffer.addTransform(1)));
	if(parent)
		parent->addChild(node);
	return node;
}

Collection<SceneNode> SceneNode::create(
	std::string const& nameHint,
	NameGenerator& nameGenerator,
	TransformBuffer &buffer,
	std::uint32_t count,
	std::shared_ptr<Node> parent)
{
	std::uint32_t baseTransform = buffer.addTransform(count);
	std::cout << "Created: transform : " << baseTransform << " -> " << baseTransform + count << std::endl;
	Collection<SceneNode> collection;
	for(unsigned i = 0; i < count; i++) {
		std::string name = nameGenerator.addNameWithSuffix(nameHint);
		collection.emplace_back(new SceneNode(name, buffer, baseTransform + i));
		if(parent)
			parent->addChild(collection.back());
	}
	return collection;
}

std::string SceneNode::getName() const
{
	return name;
}

std::uint32_t SceneNode::getTransformId() const
{
	return transformId;
}

void SceneNode::notifyGlobalUpdate()
{
	Node::notifyGlobalUpdate();
	buffer.notifyUpdate(transformId);
}

} // namespace plp
