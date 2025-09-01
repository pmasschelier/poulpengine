#ifndef FRAMEBUFFER_HPP
#define FRAMEBUFFER_HPP

#include "ObjectGL.hpp"
#include "RenderBuffer.hpp"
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

	using Attachable = std::variant<std::shared_ptr<Texture>, std::shared_ptr<RenderBuffer>>;

	enum Attachment {
		COLOR = GL_COLOR,
		STENCIL = GL_STENCIL,
		DEPTH = GL_DEPTH
	};

protected:

	explicit Framebuffer(GLuint id);

public:

	Framebuffer() = default;

	~Framebuffer() override;

	Framebuffer(Framebuffer&&) = default;
	Framebuffer& operator=(Framebuffer&&) = default;

	bool clearColor(std::uint16_t attachmentIndex, glm::vec4 const &rgba);

	void clearDepth(GLfloat value);

	void clearStencil(GLint value);

	void clearStencilAndDepth(GLfloat depthValue, GLint stencilValue);

	static Framebuffer Default;

	static void bindReadBuffer(Framebuffer const& fb);

	static void bindDrawBuffer(Framebuffer const& fb);

	static GLuint getMaxColorAttachments();

	static GLuint getMaxFramebufferWidth();

	static GLuint getMaxFramebufferHeight();

	static GLuint getMaxFramebufferLayers();

	static GLuint getMaxFramebufferSamples();

private:

	std::vector<Attachable> colorAttachments;
	Attachable depthAttachment, stencilAttachment;
};

} // namespace plp


#endif