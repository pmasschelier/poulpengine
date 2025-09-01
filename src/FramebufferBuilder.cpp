#include "FramebufferBuilder.hpp"

#include "AssetLib/Blender/BlenderDNA.h"
#include "Textures/DepthTexture.hpp"

#include <iostream>
#include <utility>

namespace plp
{

bool FramebufferBuilder::addColorAttachment(Framebuffer::Attachable attachment)
{
	if (colorAttachments.size() >= Framebuffer::getMaxColorAttachments())
		return false;
	colorAttachments.push_back(std::move(attachment));
	return true;
}

bool FramebufferBuilder::setDepthAttachment(Framebuffer::Attachable attachment)
{
	if (std::holds_alternative<Framebuffer::Attachable>(depthStencilAttachment))
		return false;
	std::get<1>(depthStencilAttachment).first = std::move(attachment);
	return true;
}

bool FramebufferBuilder::setStencilAttachment(Framebuffer::Attachable attachment)
{
	if (std::holds_alternative<Framebuffer::Attachable>(depthStencilAttachment))
		return false;
	std::get<1>(depthStencilAttachment).second = std::move(attachment);
	return true;
}

bool FramebufferBuilder::setDepthStencilAttachment(Framebuffer::Attachable attachment)
{
	if (std::holds_alternative<std::pair<Framebuffer::Attachable, Framebuffer::Attachable>>(
			depthStencilAttachment
		))
		return false;
	std::get<0>(depthStencilAttachment) = std::move(attachment);
	return true;
}

static constexpr std::string_view getFramebufferStatusStr(const GLenum status)
{
	switch (status)
	{
		CASE_VALUE(GL_FRAMEBUFFER_UNDEFINED);
		CASE_VALUE(GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT);
		CASE_VALUE(GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT);
		CASE_VALUE(GL_FRAMEBUFFER_INCOMPLETE_DRAW_BUFFER);
		CASE_VALUE(GL_FRAMEBUFFER_INCOMPLETE_READ_BUFFER);
		CASE_VALUE(GL_FRAMEBUFFER_UNSUPPORTED);
		CASE_VALUE(GL_FRAMEBUFFER_INCOMPLETE_MULTISAMPLE);
		CASE_VALUE(GL_FRAMEBUFFER_INCOMPLETE_LAYER_TARGETS);
	default:
		std::unreachable();
	}
}

struct FramebufferAttacher
{
	FramebufferAttacher(Framebuffer const &fb, GLenum attachment)
		: fb(fb),
		  attachment(attachment)
	{
	}

	void operator()(std::shared_ptr<Texture> const &texture) const
	{
		if (texture)
			glNamedFramebufferTexture(fb.getID(), attachment, texture->getID(), 0);
	}

	void operator()(std::shared_ptr<RenderBuffer> const &rb) const
	{
		if (rb)
			glNamedFramebufferRenderbuffer(fb.getID(), attachment, GL_RENDERBUFFER, rb->getID());
	}

	Framebuffer const &fb;
	GLenum attachment;
};

std::expected<Framebuffer, FramebufferBuilder::Error> FramebufferBuilder::create(
	const bool noWriteNoRead
)
{
	GLuint id;
	glCreateFramebuffers(1, &id);
	Framebuffer fb(id);
	for (unsigned i = 0; i < colorAttachments.size(); i++)
		std::visit(FramebufferAttacher(fb, GL_COLOR_ATTACHMENT0 + i), colorAttachments[i]);
	if (std::holds_alternative<Framebuffer::Attachable>(depthStencilAttachment))
	{
		std::visit(
			FramebufferAttacher(fb, GL_DEPTH_STENCIL_ATTACHMENT),
			std::get<0>(depthStencilAttachment)
		);
	}
	else
	{
		std::visit(
			FramebufferAttacher(fb, GL_DEPTH_ATTACHMENT), std::get<1>(depthStencilAttachment).first
		);
		std::visit(
			FramebufferAttacher(fb, GL_STENCIL_ATTACHMENT),
			std::get<1>(depthStencilAttachment).second
		);
	}
	if(noWriteNoRead) {
		glNamedFramebufferReadBuffer(fb.id, GL_NONE);
		glNamedFramebufferDrawBuffer(fb.id, GL_NONE);
	}
	GLenum status;
	status = glCheckNamedFramebufferStatus(fb.id, GL_DRAW_FRAMEBUFFER);
	if(status != GL_FRAMEBUFFER_COMPLETE) {
		std::cerr << "Error: framebuffer incomplete for drawing ( " << getFramebufferStatusStr(status) << " )" << std::endl;
		return std::unexpected(Error::DRAW_INCOMPLETE);
	}
	status = glCheckNamedFramebufferStatus(fb.id, GL_READ_FRAMEBUFFER);
	if(status != GL_FRAMEBUFFER_COMPLETE) {
		std::cerr << "Error: framebuffer incomplete for reading ( " << getFramebufferStatusStr(status) << " )" << std::endl;
		return std::unexpected(Error::READ_INCOMPLETE);
	}
	fb.colorAttachments = std::move(colorAttachments);
	if (std::holds_alternative<Framebuffer::Attachable>(depthStencilAttachment))
	{
		fb.depthAttachment = std::move(std::get<0>(depthStencilAttachment));
		fb.stencilAttachment = std::move(std::get<0>(depthStencilAttachment));
	}
	else
	{
		fb.depthAttachment = std::move(std::get<1>(depthStencilAttachment).first);
		fb.stencilAttachment = std::move(std::get<1>(depthStencilAttachment).second);
	}
	return fb;
}

std::expected<Framebuffer, FramebufferBuilder::Error> FramebufferBuilder::createDepthMap(
	const glm::uvec2 resolution
)
{
	FramebufferBuilder builder;
	const auto depth =
		std::make_shared<DepthTexture>(DepthTexture::createEmpty(resolution).value());
	builder.setDepthAttachment(depth);
	return builder.create(true);
}

} // namespace plp
