#ifndef TRANSFORMFEEDBACKMODEL_HPP
#define TRANSFORMFEEDBACKMODEL_HPP

#include "Model.hpp"
#include "Shaders/TransformFeedbackShaderProgram.hpp"

namespace plp
{

class TransformFeedbackModel : public Model
{

public:
	
	TransformFeedbackModel(RawModel&& rawmodel, std::shared_ptr<TransformFeedbackShaderProgram> program);

	void render(glm::mat4 modelMatrix, glm::mat3 inversedTransposedModelMatrix, const std::uint32_t queries, QueryData* data) const override;

private:

	TransformFeedbackShaderProgram* program;
	
};

} // namespace plp


#endif