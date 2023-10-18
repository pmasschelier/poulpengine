#ifndef QUERY_OBJECT_HPP
#define QUERY_OBJECT_HPP

#include <functional>
#include <GL/glew.h>

namespace plp
{

enum QueryType {
	SAMPLES_PASSED = GL_SAMPLES_PASSED,
	ANY_SAMPLES_PASSED = GL_ANY_SAMPLES_PASSED,
	ANY_SAMPLES_PASSED_CONSERVATIVE = GL_ANY_SAMPLES_PASSED_CONSERVATIVE,
	TIME_ELAPSED = GL_TIME_ELAPSED,
	TIMESTAMP = GL_TIMESTAMP,
	PRIMITIVES_GENERATED = GL_PRIMITIVES_GENERATED,
	TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN = GL_TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN
};

template<QueryType T>
class QueryObject
{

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