#include "TransformBuffer.hpp"

#include "ModelBuilder.hpp"
#include "StaticBufferStorage.hpp"

#include <cstdint>
#include <memory>

namespace plp
{

TransformBuffer::TransformBuffer()
{
	createNewBuffers();
	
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

void TransformBuffer::createNewBuffers()
{
	auto nextBuffer = std::make_shared<MappedBufferStorage<GlobalTransformData[]>>(nodeCapacity * sizeof(GlobalTransformData));
	shouldUpdateTransform.resize(nodeCapacity, true);
	
	if(globalTransforms)
		nextBuffer->copy(*globalTransforms);
	globalTransforms.swap(nextBuffer);
	globalTransforms->bind<SHADER_STORAGE_BUFFER>(ShaderProgram::GLOBAL_TRANSFORMS);
}

std::uint32_t TransformBuffer::addTransform(std::uint32_t count)
{
	if (nodeCount + count > nodeCapacity)
	{
		while (nodeCount + count > nodeCapacity)
			nodeCapacity <<= 1;
		createNewBuffers();
	}
	std::uint32_t first = nodeCount;
	nodeCount += count;
	return first;
}

void TransformBuffer::notifyUpdate(std::uint32_t transformId) {
	shouldUpdateTransform[transformId] = true;
}

bool TransformBuffer::updateTransform(SceneNode& node) {
	if(!shouldUpdateTransform[node.getTransformId()])
		return false;
	
	auto &mappedBuffer = globalTransforms->map();
	GlobalTransformData &data = mappedBuffer[node.getTransformId()];
	data.model = node.getGlobalTransformMatrix();
	data.inversedTransposedModel = node.getInversedTransposedGlobalTransformMatrix();

	shouldUpdateTransform[node.getTransformId()] = false;

	return true;
}

const StaticBufferStorage& TransformBuffer::getBuffer() const
{
	return *globalTransforms;
}

void TransformBuffer::bind(std::uint32_t baseInstance, std::uint32_t instanceCount) const
{
	const std::size_t size = sizeof(GlobalTransformData);
	globalTransforms->bind<SHADER_STORAGE_BUFFER>(ShaderProgram::GLOBAL_TRANSFORMS, baseInstance * size, instanceCount * size);
}

void TransformBuffer::cullTransforms(
	std::shared_ptr<StaticBufferStorage>& culledTransforms,
	StaticBufferStorage& commandBuffer,
	GLintptr commandOffset,
	glm::vec3 center,
	glm::vec3 extent,
	std::uint32_t baseInstance,
	std::uint32_t instanceCount)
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
		program->bind([instanceCount]() {
			glDrawArraysInstanced(POINTS, 0, 1, instanceCount);
		});
	});
}

} // namespace plp
