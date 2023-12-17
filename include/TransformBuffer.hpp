#ifndef TRANSFORMBUFFER_HPP
#define TRANSFORMBUFFER_HPP

#include "DynamicStorage.hpp"
#include "SceneNode.hpp"
#include "TransformData.hpp"

#include <list>

namespace plp
{

class TransformBuffer
{

	struct Command {
		glm::vec4 center;
		glm::vec4 extent;
		std::uint32_t transformBase;
		union {
			DrawArraysIndirectCommand command;
			DrawElementsIndirectCommand icommand;
		};
	};

	struct Instance {
		static constexpr std::uint32_t 
		CASTER = 0x1, ACTIVE_CASTER = 0x2, RECEIVER = 0x4, ACTIVE_RECEIVER = 0x8;

		std::uint32_t transformIndex;
		std::uint32_t commandIndex;
		std::uint32_t status;
	};

	enum ShaderStorageBindingPoint {
		GLOBAL_TRANSFORMS,
		INSTANCES,
		COMMANDS,
		OUTPUT_TRANSFORMS
	};

public:

	TransformBuffer();

	std::uint32_t addCommand(
		std::uint32_t elementCount,
		glm::vec3 const& center,
		glm::vec3 const& extent
	);

	std::uint32_t addTransform(std::uint32_t count);
	bool updateTransform(SceneNode& node);

	void addInstance(std::uint32_t commandIndex, std::uint32_t count);
	void updateInstance(
		std::uint32_t index,
		std::uint32_t transformInstance,
		std::uint32_t commandIndex,
		bool caster = false,
		bool receiver = true
	);

	void notifyUpdate(std::uint32_t transformId);

	void bind(std::uint32_t baseInstance, std::uint32_t instanceCount) const;

	void computeCulling();

	void cullTransforms(
		std::shared_ptr<StaticBufferStorage>& culledTransforms,
		StaticBufferStorage& commandBuffer,
		GLintptr commandOffset,
		glm::vec3 center,
		glm::vec3 extent,
		std::uint32_t baseInstance,
		std::uint32_t instanceCount
	);

protected:

	// void createNewBuffers();

private:

	static constexpr unsigned int INITIAL_NODE_CAPACITY = 128;
	DynamicStorage<GlobalTransformData> node_models;
	DynamicStorage<Command> read_commands;
	DynamicStorage<Command> write_commands;
	DynamicStorage<Instance> instances;
	DynamicStorage<GlobalTransformData> models;

	std::vector<bool> shouldUpdateTransform;
	std::map<
		std::uint32_t, // commandIndex
		std::pair<std::uint32_t, std::uint32_t> // transformBase / instanceCount
	> commandOutputBlocks;
};

} // namespace plp

#endif
