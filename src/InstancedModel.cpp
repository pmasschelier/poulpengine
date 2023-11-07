#include "InstancedModel.hpp"

namespace plp {

InstancedModel::InstancedModel(
	Model &&model,
	std::shared_ptr<TranformationBufferType> const& instancedBuffer,
	unsigned int instanceCount
) :
		model(std::move(model)),
		instancedBuffer(instancedBuffer),
		transformations(instancedBuffer->map())
{
	this->model.setInstanceCount(instanceCount);
}

InstancedModel::InstancedModel(
	Model &&model,
	std::shared_ptr<TranformationBufferType> const &instancedBuffer,
	TransformFeedbackModel &&cullingVAO,
	SharedBuffer<> const &culledBuffer,
	unsigned int instanceCount) :
		model(std::move(model)),
		instancedBuffer(instancedBuffer),
		transformations(instancedBuffer->map())
{
	this->model.setInstanceCount(instanceCount);
}

void InstancedModel::instance(TransformData const& data, unsigned int index)
{
	if(index >= model.getInstanceCount())
		throw std::runtime_error("Error: Access of an instanced buffers out of bounds (index = " + std::to_string(index) + ", size = " + std::to_string(model.getInstanceCount()) + ").");
	transformations[index] = data;
}

void InstancedModel::computeFrustumCulling()
{
	
}

Model &InstancedModel::getModel()
{
	return model;
}
}