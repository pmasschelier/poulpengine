#include "Texture2D.hpp"

#include <cassert>
#include <iostream>
#include <cstring>

namespace plp {

////////////////////////////////////////////////////////////
bool Texture2D::loadFromFile(const std::filesystem::path& filename, const IntRect& area)
{
    Image image;
    return image.loadFromFile(filename) && loadFromImage(image, area);
}


////////////////////////////////////////////////////////////
bool Texture2D::loadFromMemory(const void* data, std::size_t size, const IntRect& area)
{
    Image image;
    return image.loadFromMemory(data, size) && loadFromImage(image, area);
}


////////////////////////////////////////////////////////////
bool Texture2D::loadFromStream(InputStream& stream, const IntRect& area)
{
    Image image;
    return image.loadFromStream(stream) && loadFromImage(image, area);
}


////////////////////////////////////////////////////////////
bool Texture2D::loadFromImage(const Image& image, const IntRect& area)
{
    // Retrieve the image size
    int width = image.getSize().x;
	int height = image.getSize().y;

	bool ret = false;

    // Load the entire image if the source area is either empty or contains the whole image
    if (area.width == 0 || (area.height == 0) ||
        ((area.left <= 0) && (area.top <= 0) && (area.width >= width) && (area.height >= height)))
    {
        // Load the entire image
		ret = create(image.getSize());
        if (ret)
            update(image);
		return ret;
    }
    else
    {
        // Load a sub-area of the image

        // Adjust the rectangle to the size of the image
        IntRect rectangle = area;
        if (rectangle.left < 0)
            rectangle.left = 0;
        if (rectangle.top < 0)
            rectangle.top = 0;
        if (rectangle.left + rectangle.width > width)
            rectangle.width = width - rectangle.left;
        if (rectangle.top + rectangle.height > height)
            rectangle.height = height - rectangle.top;

        // Create the texture and upload the pixels
		ret = create(Vector2u(rectangle.getSize()));
        if (ret)
        {
            const std::uint8_t* pixels = image.getPixelsPtr() + 4 * (rectangle.left + (width * rectangle.top));
			glTextureSubImage2D(m_texture, 0, 0, 0, rectangle.width, rectangle.height, GL_RGBA, GL_UNSIGNED_INT, pixels);
            glTextureParameteri(m_texture, GL_TEXTURE_MIN_FILTER, m_isSmooth ? GL_LINEAR : GL_NEAREST);
            m_hasMipmap = false;
        }
    }
	return ret;
}


////////////////////////////////////////////////////////////
Image Texture2D::copyToImage() const
{
    // Create an array of pixels
    std::vector<std::uint8_t> pixels(m_size.x * m_size.y * 4);

	if(!m_pixelsFlipped) {
        // Texture is not flipped, we can use a direct copy
    	glGetTextureImage(m_texture, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels.size(), pixels.data());
	}
    else
    {
        // All the pixels will first be copied to a temporary array
        std::vector<std::uint8_t> flippedPixels(m_size.x * m_size.y * 4);
    	glGetTextureImage(m_texture, 0, GL_RGBA, GL_UNSIGNED_BYTE, flippedPixels.size(), flippedPixels.data());

        // Then we copy the useful pixels from the temporary array to the final one
        const std::uint8_t* src = flippedPixels.data();
        std::uint8_t* dst = pixels.data();
        int srcPitch = static_cast<int>(m_size.x * 4);
        const unsigned int dstPitch = m_size.x * 4;

        // Handle the case where source pixels are flipped vertically
		src += static_cast<unsigned int>(srcPitch * static_cast<int>((m_size.y - 1)));
		srcPitch = -srcPitch;

        for (unsigned int i = 0; i < m_size.y; ++i)
        {
            std::memcpy(dst, src, dstPitch);
            src += srcPitch;
            dst += dstPitch;
        }
    }

    // Create the image
    Image image;
    image.create(m_size, pixels.data());

    return image;
}


////////////////////////////////////////////////////////////
void Texture2D::update(const std::uint8_t* pixels)
{
    // Update the whole texture
    update(pixels, m_size, {0, 0});
}


////////////////////////////////////////////////////////////
void Texture2D::update(const std::uint8_t* pixels, const Vector2u& size, const Vector2u& dest)
{
    assert(dest.x + size.x <= m_size.x);
    assert(dest.y + size.y <= m_size.y);

    if (pixels && m_texture)
    {
        // Copy pixels from the given array to the texture
		glTextureSubImage2D(m_texture,
							0,
							static_cast<GLint>(dest.x),
							static_cast<GLint>(dest.y),
							static_cast<GLsizei>(size.x),
							static_cast<GLsizei>(size.y),
							GL_RGBA,
							GL_UNSIGNED_BYTE,
							pixels);
        glTextureParameteri(m_texture, GL_TEXTURE_MIN_FILTER, m_isSmooth ? GL_LINEAR : GL_NEAREST);
        m_hasMipmap     = false;
        m_pixelsFlipped = false;
    }
}


////////////////////////////////////////////////////////////
void Texture2D::update(const Texture2D& texture)
{
    // Update the whole texture
    update(texture, {0, 0});
}


////////////////////////////////////////////////////////////
void Texture2D::update(const Texture2D& texture, const Vector2u& dest)
{
    assert(dest.x + texture.m_size.x <= m_size.x);
    assert(dest.y + texture.m_size.y <= m_size.y);

    if (!m_texture || !texture.m_texture)
        return;
	

	// Removed GLEXT_framebuffer_object test as it is code since 3.0
	// Removed GLEXT_framebuffer_blit test as it is core since 3.0
	
	// Save the current bindings so we can restore them after we are done
	GLint readFramebuffer = 0;
	GLint drawFramebuffer = 0;

	glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &readFramebuffer);
	glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &drawFramebuffer);

	// Create the framebuffers
	GLuint sourceFrameBuffer = 0;
	GLuint destFrameBuffer   = 0;
	glCreateFramebuffers(1, &sourceFrameBuffer);
	glCreateFramebuffers(1, &destFrameBuffer);

	if (!sourceFrameBuffer || !destFrameBuffer)
	{
		std::cerr << "Cannot copy texture, failed to create a frame buffer object" << std::endl;
		return;
	}

	// Link the source texture to the source frame buffer
	glBindFramebuffer(GL_READ_FRAMEBUFFER, sourceFrameBuffer);
	glFramebufferTexture2D( GL_READ_FRAMEBUFFER,
							GL_COLOR_ATTACHMENT0,
							GL_TEXTURE_2D,
							m_texture,
							0);

	// Link the destination texture to the destination frame buffer
	glBindFramebuffer(GL_DRAW_FRAMEBUFFER, destFrameBuffer);
	glFramebufferTexture2D(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_texture, 0);

	// A final check, just to be sure...
	GLenum sourceStatus;
	sourceStatus = glCheckFramebufferStatus(GL_READ_FRAMEBUFFER);

	GLenum destStatus;
	destStatus = glCheckFramebufferStatus(GL_DRAW_FRAMEBUFFER);

	if ((sourceStatus == GL_FRAMEBUFFER_COMPLETE) && (destStatus == GL_FRAMEBUFFER_COMPLETE))
	{
		// Blit the texture contents from the source to the destination texture
		glBlitFramebuffer(0,
			texture.m_pixelsFlipped ? static_cast<GLint>(texture.m_size.y) : 0,
			static_cast<GLint>(texture.m_size.x),
			texture.m_pixelsFlipped ? 0 : static_cast<GLint>(texture.m_size.y), // Source rectangle, flip y if source is flipped
			static_cast<GLint>(dest.x),
			static_cast<GLint>(dest.y),
			static_cast<GLint>(dest.x + texture.m_size.x),
			static_cast<GLint>(dest.y + texture.m_size.y), // Destination rectangle
			GL_COLOR_BUFFER_BIT,
			GL_NEAREST);
	}
	else
	{
		std::cerr << "Cannot copy texture, failed to link texture to frame buffer" << std::endl;
	}

	// Restore previously bound framebuffers
	glBindFramebuffer(GL_READ_FRAMEBUFFER, static_cast<GLuint>(readFramebuffer));
	glBindFramebuffer(GL_DRAW_FRAMEBUFFER, static_cast<GLuint>(drawFramebuffer));

	// Delete the framebuffers
	glDeleteFramebuffers(1, &sourceFrameBuffer);
	glDeleteFramebuffers(1, &destFrameBuffer);

	// Set the parameters of this texture
	glTextureParameteri(m_texture, GL_TEXTURE_MIN_FILTER, m_isSmooth ? GL_LINEAR : GL_NEAREST);
	m_hasMipmap     = false;
	m_pixelsFlipped = false;
}


////////////////////////////////////////////////////////////
void Texture2D::update(const Image& image)
{
    // Update the whole texture
    update(image.getPixelsPtr(), image.getSize(), {0, 0});
}


////////////////////////////////////////////////////////////
void Texture2D::update(const Image& image, const Vector2u& dest)
{
    update(image.getPixelsPtr(), image.getSize(), dest);
}

////////////////////////////////////////////////////////////
void Texture2D::update(const Vector2u& size, const Vector2u& dest, unsigned int readFrameBufferId)
{
    assert(dest.x + size.x <= m_size.x);
    assert(dest.y + size.y <= m_size.y);

    if (m_texture)
    {
        // Copy pixels from the back-buffer to the texture
		glMemoryBarrier(GL_FRAMEBUFFER_BARRIER_BIT);
        glCopyTextureSubImage2D(m_texture,
								0,
								static_cast<GLint>(dest.x),
								static_cast<GLint>(dest.y),
								0,
								0,
								static_cast<GLsizei>(size.x),
								static_cast<GLsizei>(size.y));
        glTextureParameteri(m_texture, GL_TEXTURE_MIN_FILTER, m_isSmooth ? GL_LINEAR : GL_NEAREST);
        m_hasMipmap     = false;
        m_pixelsFlipped = true;
    }
}

}