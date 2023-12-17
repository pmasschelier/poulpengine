#include "TransformBuffer.hpp"

#include "ModelBuilder.hpp"
#include "StaticBufferStorage.hpp"

#include <cstdint>
#include <memory>

namespace plp
{

TransformBuffer::TransformBuffer()
	: node_models(INITIAL_NODE_CAPACITY),
	  commands(INITIAL_NODE_CAPACITY),
	  instances(INITIAL_NODE_CAPACITY),
	  models(INITIAL_NODE_CAPACITY)
{
	// createNewBuffers();

	/* const std::vector<Attribute> attributes = {
		{ Attribute::FLOAT, Attribute::VEC4, Attribute::MODEL},
		{ Attribute::FLOAT, Attribute::VEC4, Attribute::MODEL + 1},
		{ Attribute::FLOAT, Attribute::VEC4, Attribute::MODEL + 2},
		{ Attribute::FLOAT, Attribute::VEC4, Attribute::MODEL + 3},
		{ Attribute::FLOAT, Attribute::VEC3, Attribute::INVERSED_TRANSPOSED_MODEL},
		{ Attribute::FLOAT, Attribute::VEC3, Attribute::INVERSED_TRANSPOSED_MODEL + 1},
		{ Attribute::FLOAT, Attribute::VEC3, Attribute::INVERSED_TRANSPOSED_MODEL + 2},
	};

	ModelBuilder builder(nodeCapacity, POINTS);
	builder.addBuffer(globalTransforms, attributes);
	builder.create();

	cullingModel = std::make_unique<TransformFeedbackModel>(builder.create(), ShaderBuilder::getCommonTransformFeedbackProgram(CULLING_PROGRAM)); */
}

std::uint32_t TransformBuffer::addCommand(
	std::uint32_t elementCount,
	glm::vec3 const& center,
	glm::vec3 const& extent
)
{
	std::uint32_t commandIndex = commands.create(1);
	auto &command_ref = commands.map()[commandIndex];
	command_ref.center = glm::vec4(center, 1.f);
	command_ref.extent = glm::vec4(extent, 0.f);
	command_ref.icommand = DrawElementsIndirectCommand { elementCount, 0 };
	return commandIndex;
}

std::uint32_t TransformBuffer::addTransform(std::uint32_t count)
{
	std::uint32_t first = node_models.create(count);
	shouldUpdateTransform.resize(node_models.getCapacity(), true);
	return first;
}

void TransformBuffer::notifyUpdate(std::uint32_t transformId)
{
	shouldUpdateTransform[transformId] = true;
}

bool TransformBuffer::updateTransform(SceneNode& node) {
	assert(node.getTransformId() < node_models.getSize());
	if(!shouldUpdateTransform[node.getTransformId()])
		return false;
	
	auto &mappedBuffer = node_models.map();
	mappedBuffer[node.getTransformId()].model = node.getGlobalTransformMatrix();
	mappedBuffer[node.getTransformId()].inversedTransposedModel = node.getInversedTransposedGlobalTransformMatrix();

	shouldUpdateTransform[node.getTransformId()] = false;

	return true;
}

void TransformBuffer::addInstance(std::uint32_t commandIndex, std::uint32_t count)
{
	instances.create(count);
	models.create(count);
	auto [outputBlock, occured] = commandOutputBlocks.try_emplace(commandIndex, std::make_pair(0u, 0u));
	auto& commandBuffer = commands.map();
	if(occured && outputBlock != commandOutputBlocks.begin()) {
		auto previous = outputBlock;
		previous--;
		outputBlock->second.first = previous->second.first + previous->second.second;
	}
	outputBlock->second.second += count;
	for(; outputBlock != commandOutputBlocks.end(); outputBlock++) {
		std::uint32_t transformBase = outputBlock->second.first + count;
		outputBlock->second.first = transformBase;
		commandBuffer[outputBlock->first].transformBase = transformBase;
	}
}

void TransformBuffer::updateInstance(
	std::uint32_t index,
	std::uint32_t transformIndex,
	std::uint32_t commandIndex,
	bool caster,
	bool receiver
)
{
	assert(index <= instances.getSize());

	auto& mappedBuffer = instances.map();
	mappedBuffer[index].transformIndex = transformIndex;
	mappedBuffer[index].commandIndex = commandIndex;
	std::uint32_t status = 0;
	if(caster) status |= Instance::CASTER;
	if(receiver) status |= Instance::RECEIVER;
	mappedBuffer[index].status = status;
}

void TransformBuffer::bind(std::uint32_t baseInstance, std::uint32_t instanceCount) const
{
	const std::size_t size = sizeof(GlobalTransformData);
	node_models.bind<SHADER_STORAGE_BUFFER>(ShaderProgram::GLOBAL_TRANSFORMS, baseInstance * size, instanceCount * size);
}

void TransformBuffer::computeCulling()
{
	if(instances.getSize() < 1)
		return;
	node_models.bind<SHADER_STORAGE_BUFFER>(TransformBuffer::GLOBAL_TRANSFORMS);
	models.bind<SHADER_STORAGE_BUFFER>(TransformBuffer::OUTPUT_TRANSFORMS);
	commands.bind<SHADER_STORAGE_BUFFER>(TransformBuffer::COMMANDS);
	instances.bind<SHADER_STORAGE_BUFFER>(TransformBuffer::INSTANCES);

	ShaderBuilder::getCommonComputeShader(CULLING_COMPUTE_SHADER)->execute(glm::uvec3(1 + (instances.getSize() - 1) / 64, 1, 1));

	models.bind<SHADER_STORAGE_BUFFER>(ShaderProgram::GLOBAL_TRANSFORMS);
}

void TransformBuffer::cullTransforms(
	std::shared_ptr<StaticBufferStorage> &culledTransforms, StaticBufferStorage &commandBuffer, GLintptr commandOffset, glm::vec3 center,
	glm::vec3 extent, std::uint32_t baseInstance, std::uint32_t instanceCount
)
{
	GLuint vao;
	glCreateVertexArrays(1, &vao);
	bind(baseInstance, instanceCount);

	auto program = ShaderBuilder::getCommonTransformFeedbackProgram(CULLING_PROGRAM);
	program->setUniform("aabbCenter", center);
	program->setUniform("aabbExtent", extent);
	program->getTransformFeedBackObject().setBuffer(culledTransforms, 0);
	glBindVertexArray(vao);

	commandBuffer.bind<QUERY_BUFFER>();

	QueryObject<TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN> query;
	query.query(commandBuffer, commandOffset, [this, instanceCount, &program]() {
		program->bind([instanceCount]() { glDrawArraysInstanced(POINTS, 0, 1, instanceCount); });
	});
}

} // namespace plp
