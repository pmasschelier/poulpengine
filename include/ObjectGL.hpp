#ifndef OBJECT_GL_HPP
#define OBJECT_GL_HPP

#include <GL/glew.h>

#include <utility>

namespace plp
{

class ObjectGL {

public:

	ObjectGL(ObjectGL&) = delete;
	ObjectGL& operator=(ObjectGL&) = delete;

	ObjectGL(ObjectGL&& other) noexcept : id(std::exchange(other.id, 0))
	{}

	ObjectGL& operator=(ObjectGL&& other) noexcept
	{
		id = std::exchange(other.id, 0);
		return *this;
	}

	virtual ~ObjectGL() = default;

	[[nodiscard]] GLuint getID() const {
		return id;
	}

protected:

	ObjectGL() = default;

	GLuint id{};

};

} // namespace plp


#endif