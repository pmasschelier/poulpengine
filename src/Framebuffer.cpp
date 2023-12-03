#include "Framebuffer.hpp"

#include <glm/gtc/type_ptr.hpp>

namespace plp
{

Framebuffer::Framebuffer()
{
	glCreateFramebuffers(1, &id);
}

Framebuffer::~Framebuffer()
{
	glDeleteFramebuffers(1, &id);
}

bool Framebuffer::clearColor(std::uint16_t attachmentIndex, glm::vec4 const& rgba)
{
	if(attachmentIndex < colorAttachments.size())
		return false;
	glClearNamedFramebufferfv(id, GL_COLOR, attachmentIndex, glm::value_ptr(rgba));
	return true;
}

bool Framebuffer::clearDepth(GLfloat value)
{
	glClearNamedFramebufferfv(id, GL_DEPTH, 0, &value);
}

bool Framebuffer::clearStencil(GLint value)
{
	glClearNamedFramebufferiv(id, GL_STENCIL, 0, &value);
}

bool Framebuffer::clearStencilAndDepth(GLfloat depthValue, GLuint stencilValue)
{
	glClearNamedFramebufferfi(id, GL_DEPTH_STENCIL, 0, depthValue, stencilValue);
}

GLuint Framebuffer::getMaxColorAttachments() {
	static GLint value = -1;
	if(value == -1)
		glGetIntegerv(GL_MAX_COLOR_ATTACHMENTS, &value);
	return static_cast<GLuint>(value);
}
	
} // namespace plp