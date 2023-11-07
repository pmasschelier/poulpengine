#include "TransformFeedbackModel.hpp"

namespace plp
{

TransformFeedbackModel::TransformFeedbackModel(RawModel&& rawmodel, std::shared_ptr<TransformFeedbackShaderProgram> program) :
	Model(std::move(rawmodel), program),
	program(program.get())
{

}

void TransformFeedbackModel::render(glm::mat4 modelMatrix, glm::mat3 inversedTransposedModelMatrix, const std::uint32_t queries, QueryData *data) const
{
	
}

} // namespace plp
