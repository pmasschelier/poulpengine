#ifndef SCENENODE_HPP
#define SCENENODE_HPP

#include "Node.hpp"

namespace plp {

class TransformBuffer;
class NameGenerator;

class SceneNode : public Node {

protected:

	SceneNode(std::string const& name, TransformBuffer& buffer, std::uint32_t transformId);

public:

	static std::shared_ptr<SceneNode>
	create(std::string const& name, TransformBuffer& buffer, std::shared_ptr<Node> parent = nullptr);

	static Collection<SceneNode> create(
		std::string const& nameHint,
		NameGenerator& nameGenerator,
		TransformBuffer& buffer,
		std::uint32_t count,
		std::shared_ptr<Node> parent = nullptr
	);

	std::string getName() const;

	std::uint32_t getTransformId() const;

protected:
	
	void notifyGlobalUpdate() override;

private:

	std::string name;

	std::uint32_t transformId;

	TransformBuffer& buffer;

};

} // namespace plp

#endif