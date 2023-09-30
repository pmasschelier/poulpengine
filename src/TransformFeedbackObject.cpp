#include "TransformFeedbackObject.hpp"
#include <iostream>

namespace plp
{

TransformFeedbackObject::TransformFeedbackObject()
{
	glCreateTransformFeedbacks(1, &id);
}

TransformFeedbackObject::~TransformFeedbackObject()
{
	glDeleteTransformFeedbacks(1, &id);
}

void TransformFeedbackObject::bindBufferBase(GLuint index, GLuint buffer) const
{
	Binder binder(*this, true);
	glBindBufferBase(GL_TRANSFORM_FEEDBACK_BUFFER, index, buffer);
}

GLuint TransformFeedbackObject::record(GLenum primitiveMode, bool recordPrimitivesGenerated, std::function<void()> drawAction) const
{
	auto draw = [primitiveMode, &drawAction]() {
		glBeginTransformFeedback(primitiveMode);
		drawAction();
		glEndTransformFeedback();
	};
	if(recordPrimitivesGenerated)
		return query.querySync(draw);
	draw();
	return 0;
}

GLuint TransformFeedbackObject::bind(bool save) const
{
	GLint current = 0;
	if(save)
		glGetIntegerv(GL_TRANSFORM_FEEDBACK_BINDING, &current);
	glBindTransformFeedback(GL_TRANSFORM_FEEDBACK, id);
	return current;
}

void TransformFeedbackObject::unbind(GLuint resetValue) const
{
	glBindTransformFeedback(GL_TRANSFORM_FEEDBACK, resetValue);
}



} // namespace plp
