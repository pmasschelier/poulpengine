#ifndef TRANSFORMFEEDBACK_SHADERPROGRAM_HPP
#define TRANSFORMFEEDBACK_SHADERPROGRAM_HPP

#include "Shaders/ShaderProgram.hpp"
#include "TransformFeedbackObject.hpp"
#include "RawModel.hpp"

namespace plp
{



class TransformFeedbackShaderProgram : public ShaderProgram
{

	friend ShaderBuilder;
	
private:

	TransformFeedbackShaderProgram(PrimitiveType recordedPrimitive, std::vector<std::string> const& recordedAttributesNames);

public:

	TransformFeedbackShaderProgram(TransformFeedbackShaderProgram&) =  delete;
	TransformFeedbackShaderProgram& operator=(TransformFeedbackShaderProgram&) = delete;

	TransformFeedbackShaderProgram(TransformFeedbackShaderProgram&&) = default;
	TransformFeedbackShaderProgram& operator=(TransformFeedbackShaderProgram&&) = default;

	TransformFeedbackObject& getTransformFeedBackObject();
	
	void bind(std::function<void()> const& action, bool save = false) const;

private:

	TransformFeedbackObject tf;

	PrimitiveType recordedPrimitive;

};


} // namespace plp


#endif