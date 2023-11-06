#ifndef INSTANCEDMODEL_HPP
#define INSTANCEDMODEL_HPP

#include "Model.hpp"
#include "MappedBufferStorage.hpp"

namespace plp
{

template<typename S>
class InstancedModel
{

public:

	using TranformationBufferType = MappedBufferStorage<ARRAY_BUFFER, S[]>;
	
	InstancedModel(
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

	Model& getModel() {
		return model;
	}

	void instance(S data, unsigned int index)
	{
		if(index >= model.getInstanceCount())
			throw std::runtime_error("Error: Access of an instanced buffers out of bounds (index = " + std::to_string(index) + ", size = " + std::to_string(model.getInstanceCount()) + ").");
		transformations[index] = data;
	}

private:

	Model model;

	std::shared_ptr<TranformationBufferType> instancedBuffer;
	std::shared_ptr<TranformationBufferType> culledInstancedBuffer;
	const TranformationBufferType::MappedPtr& transformations;

	static std::shared_ptr<ShaderProgram> cullingProgram;

};

	
} // namespace plp


#endif