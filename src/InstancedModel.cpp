#include "InstancedModel.hpp"

namespace plp {

InstancedModel::InstancedModel(
	Model &&model,
	std::shared_ptr<TranformationBufferType> const& instancedBuffer,
	unsigned int instanceCount
) :
		Model(std::forward<Model>(model)),
		instancedBuffer(instancedBuffer),
		transformations(instancedBuffer->map())
{
	setInstanceCount(instanceCount);
}

InstancedModel::InstancedModel(
	Model &&model,
	std::shared_ptr<TranformationBufferType> const &instancedBuffer,
	TransformFeedbackModel &&cullingModel,
	unsigned int instanceCount) :
		Model(std::forward<Model>(model)),
		cullingModel(std::make_unique<TransformFeedbackModel>(std::forward<TransformFeedbackModel>(cullingModel))),
		instancedBuffer(instancedBuffer),
		transformations(instancedBuffer->map())
{
	setInstanceCount(instanceCount);
}

void InstancedModel::instance(TransformData const& data, unsigned int index)
{
	if(index >= getInstanceCount())
		throw std::runtime_error("Error: Access of an instanced buffers out of bounds (index = " + std::to_string(index) + ", size = " + std::to_string(getInstanceCount()) + ").");
	transformations[index] = data;
}

void InstancedModel::computeFrustumCulling()
{
	if(cullingModel)
		cullingModel->render();
}

}