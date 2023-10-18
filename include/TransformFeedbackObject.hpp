#ifndef TRANSFORM_FEEDBACK_OBJECT_HPP
#define TRANSFORM_FEEDBACK_OBJECT_HPP

#include <GL/glew.h>

#include "QueryObject.hpp"
#include "StaticBufferStorage.hpp"

#include <functional>
#include <memory>
#include <vector>

namespace plp
{

class TransformFeedbackObject
{

public:

	TransformFeedbackObject();

	~TransformFeedbackObject();

	GLuint record(GLenum primitiveMode, std::function<void()> drawAction, bool save = false) const;

	bool setBuffer(std::shared_ptr<StaticBufferStorage<>> const& buffer, unsigned char index = 0);

	std::shared_ptr<StaticBufferStorage<>> getBuffer(unsigned char index) const;

	GLuint getID() const;

	static unsigned int getMaxTransformFeedbackBuffers();

private:

	GLuint id{};

	QueryObject<TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN> query;

	std::vector<std::shared_ptr<StaticBufferStorage<>>> buffers;

	bool recordPrimitivesGenerated = false;

};

} // namespace plp

#endif