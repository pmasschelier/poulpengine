#include "RenderBuffer.hpp"

namespace plp
{

RenderBuffer::RenderBuffer(const SizedInternalFormat format)
	: format(format)
{
	glCreateRenderbuffers(1, &id);
}

RenderBuffer::~RenderBuffer()
{
	glDeleteRenderbuffers(1, &id);
}

std::optional<RenderBuffer> RenderBuffer::create(
	const glm::uvec2 size, const SizedInternalFormat format, const unsigned int samples
)
{
	RenderBuffer rb(format);
	glNamedRenderbufferStorageMultisample(rb.getID(), samples, format, size.x, size.y);
	return rb;
}

} // namespace plp
