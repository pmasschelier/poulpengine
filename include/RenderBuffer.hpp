#ifndef POULPENGINE_RENDERBUFFER_HPP
#define POULPENGINE_RENDERBUFFER_HPP

#include "ObjectGL.hpp"
#include "PixelFormat.hpp"

#include <glm/vec2.hpp>
#include <optional>

namespace plp
{

class RenderBuffer : public ObjectGL
{
protected:

	explicit RenderBuffer(SizedInternalFormat format);

public:

	RenderBuffer(RenderBuffer &&) = default;
	RenderBuffer &operator=(RenderBuffer &&) = default;

	static std::optional<RenderBuffer> create(
		glm::uvec2 size, SizedInternalFormat format = RGB8, unsigned int samples = 0
	);

	~RenderBuffer() override;

private:

	SizedInternalFormat format;
};

} // namespace plp

#endif // POULPENGINE_RENDERBUFFER_HPP
