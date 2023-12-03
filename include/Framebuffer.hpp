#ifndef FRAMEBUFFER_HPP
#define FRAMEBUFFER_HPP

#include "ObjectGL.hpp"
#include "Textures/Texture.hpp"
#include "Utils.hpp"

#include <glm/vec4.hpp>

namespace plp
{

class FramebufferBuilder;

class Framebuffer : public ObjectGL
{

	friend FramebufferBuilder;

public:

	enum Attachment {
		COLOR = GL_COLOR,
		STENCIL = GL_STENCIL,
		DEPTH = GL_DEPTH
	};

private:

	Framebuffer();

public:

	~Framebuffer();

	Framebuffer(Framebuffer&&) = default;
	Framebuffer& operator=(Framebuffer&&) = default;

	bool clearColor(std::uint16_t attachmentIndex, glm::vec4 const& rgba);

	bool clearDepth(GLfloat value);

	bool clearStencil(GLint value);

	bool clearStencilAndDepth(GLfloat depthValue, GLuint stencilValue);

	static GLuint getMaxColorAttachments();

private:

	Collection<Texture> colorAttachments;
	std::shared_ptr<Texture> depthAttachment, stencilAttachment;

};
	
} // namespace plp


#endif