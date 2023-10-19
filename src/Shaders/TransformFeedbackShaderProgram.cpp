#include "Shaders/TransformFeedbackShaderProgram.hpp"

namespace plp
{

TransformFeedbackShaderProgram::TransformFeedbackShaderProgram(PrimitiveType recordedPrimitive, std::vector<std::string> const& recordedAttributesNames) :
	recordedPrimitive(recordedPrimitive)
{
	std::vector<const char*> recordedVarNamesPtrs;
	recordedVarNamesPtrs.reserve(recordedAttributesNames.size());
	for(auto& name: recordedAttributesNames)
		recordedVarNamesPtrs.push_back(name.c_str());

	glTransformFeedbackVaryings(getID(),
		static_cast<GLsizei>(recordedVarNamesPtrs.size()),
		recordedVarNamesPtrs.data(),
		GL_INTERLEAVED_ATTRIBS
	);
}

TransformFeedbackObject& TransformFeedbackShaderProgram::getTransformFeedBackObject()
{
	return tf;
}

void TransformFeedbackShaderProgram::bind(std::function<void()> const &action, bool save) const
{
	ShaderProgram::bind([this, &action, save]() {
		tf.record(recordedPrimitive, action, save);
	}, save);
}

/* GLuint TransformFeedbackShaderProgram::bind(bool save) const
{
	tf.bind(save);
	ShaderProgram::bind(save);
}
void TransformFeedbackShaderProgram::unbind(GLuint resetValue) const
{
	ShaderProgram::unbind(resetValue);
} */

} // namespace plp
