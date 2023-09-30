#ifndef TRANSFORM_FEEDBACK_OBJECT_HPP
#define TRANSFORM_FEEDBACK_OBJECT_HPP

#include <GL/glew.h>

#include "Binder.hpp"
#include "QueryObject.hpp"

#include <functional>

namespace plp
{

class TransformFeedbackObject : public Bindable
{

public:

	TransformFeedbackObject();

	~TransformFeedbackObject();

	GLuint record(GLenum primitiveMode, bool recordPrimitivesGenerated, std::function<void()> drawAction) const;

	void bindBufferBase(GLuint index, GLuint buffer) const;

private:

	GLuint bind(bool save = false) const;

	void unbind(GLuint resetValue = 0) const;

	GLuint id{};

	QueryObject<GL_TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN> query;

};

} // namespace plp

#endif