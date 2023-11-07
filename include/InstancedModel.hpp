#ifndef INSTANCEDMODEL_HPP
#define INSTANCEDMODEL_HPP

#include "Model.hpp"
#include "TransformFeedbackModel.hpp"
#include "MappedBufferStorage.hpp"

namespace plp
{

class InstancedModel
{

public:

	struct TransformData {
		glm::mat4 model;
		glm::mat3 inversedTransposedModel;
	};

	using TranformationBufferType = MappedBufferStorage<ARRAY_BUFFER, TransformData[]>;
	
	InstancedModel(
		Model &&model,
		std::shared_ptr<TranformationBufferType> const& instancedBuffer,
		unsigned int instanceCount
	);

	InstancedModel(
		Model &&model,
		std::shared_ptr<TranformationBufferType> const& instancedBuffer,
		TransformFeedbackModel &&cullingVAO,
		SharedBuffer<> const& culledBuffer,
		unsigned int instanceCount
	);

	void computeFrustumCulling();

	Model& getModel();
	
	void instance(TransformData const& data, unsigned int index);

private:

	Model model;

	std::shared_ptr<TranformationBufferType> instancedBuffer;
	SharedBuffer<> culledInstancedBuffer;
	const TranformationBufferType::MappedPtr& transformations;

};

	
} // namespace plp


#endif