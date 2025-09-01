#ifndef FRAMEBUFFERBUILDER_HPP
#define FRAMEBUFFERBUILDER_HPP

#include "Framebuffer.hpp"
#include "RenderBuffer.hpp"
#include "Textures/Texture.hpp"
#include "Utils.hpp"

#include <glm/vec2.hpp>
#include <optional>

namespace plp
{

class FramebufferBuilder
{
	
public:

	enum class Error
	{
		DRAW_INCOMPLETE,
		READ_INCOMPLETE,
	};

	FramebufferBuilder() = default;

	bool addColorAttachment(Framebuffer::Attachable attachment);
	bool setDepthAttachment(Framebuffer::Attachable attachment);
	bool setStencilAttachment(Framebuffer::Attachable attachment);
	bool setDepthStencilAttachment(Framebuffer::Attachable attachment);

	std::expected<Framebuffer, Error> create(bool noWriteNoRead = false);

	std::expected<Framebuffer, Error> static createDepthMap(glm::uvec2 resolution);

private:

	std::vector<Framebuffer::Attachable> colorAttachments;
	std::variant<
		Framebuffer::Attachable, std::pair<Framebuffer::Attachable, Framebuffer::Attachable>>
		depthStencilAttachment;
};

} // namespace plp


#endif