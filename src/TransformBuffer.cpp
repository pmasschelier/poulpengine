#include "TransformBuffer.hpp"

#include "ModelBuilder.hpp"
#include "StaticBufferStorage.hpp"

#include <cstdint>
#include <memory>

namespace plp
{

TransformBuffer::TransformBuffer() :
	models(INITIAL_NODE_CAPACITY),
	commands(INITIAL_NODE_CAPACITY),
	instances(INITIAL_NODE_CAPACITY)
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
	Command const& command,
	bool caster,
	bool receiver
)
{
	const std::uint32_t commandIndex = commands.create(1);
	auto command_ref = commands.map();
	command_ref[commandIndex] = command;

	// NOTE: https://stackoverflow.com/a/63677494
	const std::uint32_t count =
		std::visit([](auto &&cmd) { return cmd.instanceCount; }, command.command);
	const std::uint32_t transformIndex = addTransform(count);

	const std::uint32_t baseInstance = instances.create(count);
	auto instanceBuffer = instances.map();
	for (uint32_t i = 0; i < count; i++)
	{
		auto &instanceRef = instanceBuffer[baseInstance + i];
		instanceRef.transformIndex = transformIndex;
		instanceRef.commandIndex = commandIndex;
		instanceRef.status = (Instance::CASTER * caster) | (Instance::RECEIVER * receiver);
	}
	return transformIndex;
}

std::uint32_t TransformBuffer::addTransform(std::uint32_t count)
{
	const std::uint32_t first = models.create(count);
	shouldUpdateTransform.resize(models.getCapacity(), true);
	return first;
}

void TransformBuffer::notifyUpdate(std::uint32_t transformId) {
	shouldUpdateTransform[transformId] = true;
}

bool TransformBuffer::updateTransform(SceneNode& node) {
	// if(!shouldUpdateTransform[node.getTransformId()])
	//	return false;
	if (!mapped_transforms)
		mapped_transforms = models.map();
	mapped_transforms[node.getTransformId()] = node.getGlobalTransformMatrix();

	shouldUpdateTransform[node.getTransformId()] = false;

	return true;
}

void TransformBuffer::bind(std::uint32_t baseInstance, std::uint32_t instanceCount) const
{
	constexpr std::size_t size = sizeof(GlobalTransformData);
	mapped_transforms.reset();
	models.bind<SHADER_STORAGE_BUFFER>(ShaderProgram::GLOBAL_TRANSFORMS, baseInstance * size, instanceCount * size);
}

void TransformBuffer::computeCulling()
{
	models.bind<SHADER_STORAGE_BUFFER>(ShaderProgram::GLOBAL_TRANSFORMS);
	commands.bind<SHADER_STORAGE_BUFFER>(ShaderProgram::COMMANDS);
	instances.bind<SHADER_STORAGE_BUFFER>(ShaderProgram::INSTANCES);
}

void TransformBuffer::cullTransforms(
	std::shared_ptr<StaticBufferStorage> &culledTransforms, StaticBufferStorage &commandBuffer,
	GLintptr commandOffset,
	glm::vec3 center,
	glm::vec3 extent,
	std::uint32_t baseInstance,
	std::uint32_t instanceCount, std::uint32_t *passedInstances
) const
{
	mapped_transforms.reset();
	GLuint vao;
	glCreateVertexArrays(1, &vao);
	bind(baseInstance, instanceCount);

	auto program = ShaderBuilder::getCommonTransformFeedbackProgram(CULLING_PROGRAM);
	program->setUniform("aabbCenter", center);
	program->setUniform("aabbExtent", extent);
	program->getTransformFeedBackObject().setBuffer(culledTransforms, 0);
	glBindVertexArray(vao);

	commandBuffer.bind<QUERY_BUFFER>();

	const Query query(IndexedQueryTarget::TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN, 0);
	const auto result = Query::record(query, [instanceCount, &program]() {
		program->bind([instanceCount]() {
			glDrawArraysInstanced(POINTS, 0, 1, static_cast<GLsizei>(instanceCount));
		});
	});
	result.get(commandBuffer, commandOffset);
	if (passedInstances != nullptr)
		*passedInstances = result.get().value();
}

} // namespace plp
