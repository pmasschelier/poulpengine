#ifndef QUERY_OBJECT_HPP
#define QUERY_OBJECT_HPP

#include <functional>
#include <GL/glew.h>

namespace plp
{

template<GLenum T>
class QueryObject
{

	static_assert(
		T ==  GL_SAMPLES_PASSED ||
		T ==  GL_ANY_SAMPLES_PASSED ||
		T ==  GL_ANY_SAMPLES_PASSED_CONSERVATIVE ||
		T ==  GL_TIME_ELAPSED ||
		T ==  GL_TIMESTAMP ||
		T ==  GL_PRIMITIVES_GENERATED ||
		T ==  GL_TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN,
		"Template parameter T of QueryObject<T> should be a valid OpenGL Query target."
	);

private:

	GLuint id{};

public:

	QueryObject();

	~QueryObject();

	GLint querySync(std::function<void()> drawAction, GLuint index = 0) const;
};

} // namespace plp

#include "QueryObject.inl"

#endif