#include "FramebufferBuilder.hpp"

namespace plp
{

void FramebufferBuilder::addColorAttachment(std::shared_ptr<Texture> texture)
{
	colorAttachments.push_back(texture);
}

void FramebufferBuilder::setDepthAttachment(std::shared_ptr<Texture> depthTexture)
{
	depthAttachment = depthTexture;
}

void FramebufferBuilder::setStencilAttachment(std::shared_ptr<Texture> stencilTexture)
{
	stencilAttachment = stencilTexture;
}

std::optional<Framebuffer> FramebufferBuilder::create(bool noWriteNoRead) {
	if(!noWriteNoRead && colorAttachments.empty())
		return std::nullopt;
	Framebuffer fb;
	for(unsigned i = 0; i < colorAttachments.size(); i++) {
		glNamedFramebufferTexture(fb.id, GL_COLOR_ATTACHMENT0 + i, colorAttachments[i]->getID(), 0);
	}
	if(stencilAttachment != nullptr) {
		if(stencilAttachment == depthAttachment)
			glNamedFramebufferTexture(fb.id, GL_DEPTH_STENCIL_ATTACHMENT, stencilAttachment->getID(), 0);
		else
			glNamedFramebufferTexture(fb.id, GL_STENCIL_ATTACHMENT, stencilAttachment->getID(), 0);
	}
	if(depthAttachment != nullptr)
		glNamedFramebufferTexture(fb.id, GL_DEPTH_ATTACHMENT, depthAttachment->getID(), 0);
	if(noWriteNoRead) {
		glNamedFramebufferReadBuffer(fb.id, GL_NONE);
		glNamedFramebufferDrawBuffer(fb.id, GL_NONE);
	}
	fb.colorAttachments = std::move(colorAttachments);
	fb.depthAttachment = std::move(depthAttachment);
	fb.stencilAttachment = std::move(stencilAttachment);
	return fb;
}

} // namespace plp
