#ifndef INSTANCEDMODEL_HPP
#define INSTANCEDMODEL_HPP

#include "Model.hpp"
#include "TransformFeedbackModel.hpp"
#include "MappedBufferStorage.hpp"

namespace plp
{

class InstancedModel : public Model
{

public:

	struct TransformData {
		glm::mat4 model;
		glm::mat3 inversedTransposedModel;
	};

	using TranformationBufferType = MappedBufferStorage<TransformData[]>;
	
	InstancedModel(
		Model &&model,
		std::shared_ptr<TranformationBufferType> const& instancedBuffer,
		unsigned int instanceCount
	);

	InstancedModel(
		Model &&model,
		std::shared_ptr<TranformationBufferType> const& instancedBuffer,
		TransformFeedbackModel &&cullingModel,
		unsigned int instanceCount
	);

	void computeFrustumCulling();
	
	void instance(TransformData const& data, unsigned int index);

private:

	std::shared_ptr<StaticBufferStorage> drawBuffer;

	std::unique_ptr<TransformFeedbackModel> cullingModel;

	std::shared_ptr<TranformationBufferType> instancedBuffer;
	const TranformationBufferType::MappedPtr& transformations;

};

	
} // namespace plp


#endif