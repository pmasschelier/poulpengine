////////////////////////////////////////////////////////////
//
// SFML - Simple and Fast Multimedia Library
// Copyright (C) 2007-2023 Laurent Gomila (laurent@sfml-dev.org)
//
// This software is provided 'as-is', without any express or implied warranty.
// In no event will the authors be held liable for any damages arising from the use of this software.
//
// Permission is granted to anyone to use this software for any purpose,
// including commercial applications, and to alter it and redistribute it freely,
// subject to the following restrictions:
//
// 1. The origin of this software must not be misrepresented;
//    you must not claim that you wrote the original software.
//    If you use this software in a product, an acknowledgment
//    in the product documentation would be appreciated but is not required.
//
// 2. Altered source versions must be plainly marked as such,
//    and must not be misrepresented as being the original software.
//
// 3. This notice may not be removed or altered from any source distribution.
//
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////

/* Replace this:
 * #include <SFML/Graphics/GLCheck.hpp>
 * #include <SFML/Graphics/Image.hpp>
 * #include <SFML/Graphics/Texture.hpp>
 * #include <SFML/Graphics/TextureSaver.hpp>
 * 
 * #include <SFML/Window/Context.hpp>
 * #include <SFML/Window/Window.hpp>
 * 
 * #include <SFML/System/Err.hpp>
 * 
 * With this: */
#include "SFML-based/Image.hpp"
#include "SFML-based/Texture.hpp"
#include "SFML-based/Err.hpp"
#include "PoulpEngine.hpp"
////////////////////////////////////////////////////////////

#include <atomic>
#include <ostream>
#include <utility>

#include <cassert>
#include <climits>
#include <cstring>


namespace
{
// A nested named namespace is used here to allow unity builds of SFML.
namespace TextureImpl
{
// Thread-safe unique identifier generator,
// is used for states cache (see RenderTarget)
std::uint64_t getUniqueId() noexcept
{
    static std::atomic<std::uint64_t> id(1); // start at 1, zero is "no texture"

    return id.fetch_add(1);
}
} // namespace TextureImpl
} // namespace


namespace plp
{
////////////////////////////////////////////////////////////
Texture::Texture() : m_cacheId(TextureImpl::getUniqueId())
{
}


////////////////////////////////////////////////////////////
Texture::Texture(const Texture& copy) :
// GlResource(copy),
m_isSmooth(copy.m_isSmooth),
m_sRgb(copy.m_sRgb),
m_isRepeated(copy.m_isRepeated),
m_cacheId(TextureImpl::getUniqueId())
{
    if (copy.m_texture)
    {
        if (create(copy.getSize()))
        {
            update(copy);
        }
        else
        {
            err() << "Failed to copy texture, failed to create new texture" << std::endl;
        }
    }
}


////////////////////////////////////////////////////////////
Texture::~Texture()
{
    // Destroy the OpenGL texture
    if (m_texture)
    {
        // const TransientContextLock lock;

        const GLuint texture = m_texture;
        glDeleteTextures(1, &texture);
    }
}

////////////////////////////////////////////////////////////
Texture::Texture(Texture&& right) noexcept :
m_size(std::exchange(right.m_size, {})),
m_actualSize(std::exchange(right.m_actualSize, {})),
m_texture(std::exchange(right.m_texture, 0)),
m_isSmooth(std::exchange(right.m_isSmooth, false)),
m_sRgb(std::exchange(right.m_sRgb, false)),
m_isRepeated(std::exchange(right.m_isRepeated, false)),
m_fboAttachment(std::exchange(right.m_fboAttachment, false)),
m_cacheId(std::exchange(right.m_cacheId, 0))
{
}

////////////////////////////////////////////////////////////
Texture& Texture::operator=(Texture&& right) noexcept
{
    // Catch self-moving.
    if (&right == this)
    {
        return *this;
    }

    // Destroy the OpenGL texture
    if (m_texture)
    {
        const GLuint texture = m_texture;
        glDeleteTextures(1, &texture);
    }

    // Move old to new.
    m_size          = std::exchange(right.m_size, {});
    m_actualSize    = std::exchange(right.m_actualSize, {});
    m_texture       = std::exchange(right.m_texture, 0);
    m_isSmooth      = std::exchange(right.m_isSmooth, false);
    m_sRgb          = std::exchange(right.m_sRgb, false);
    m_isRepeated    = std::exchange(right.m_isRepeated, false);
    m_fboAttachment = std::exchange(right.m_fboAttachment, false);
    m_cacheId       = std::exchange(right.m_cacheId, 0);
    return *this;
}


////////////////////////////////////////////////////////////
bool Texture::create(const Vector2u& size)
{
    // Check if texture parameters are valid before creating it
    if ((size.x == 0) || (size.y == 0))
    {
        err() << "Failed to create texture, invalid size (" << size.x << "x" << size.y << ")" << std::endl;
        return false;
    }

    // Check the maximum texture size
    const unsigned int maxSize = getMaximumSize();
    if ((size.x > maxSize) || (size.y > maxSize))
    {
        err() << "Failed to create texture, its internal size is too high "
              << "(" << size.x << "x" << size.y << ", "
              << "maximum is " << maxSize << "x" << maxSize << ")" << std::endl;
        return false;
    }

    // All the validity checks passed, we can store the new texture settings
    m_size          = size;
    m_actualSize    = size;
    m_pixelsFlipped = false;
    m_fboAttachment = false;

    // Create the OpenGL texture if it doesn't exist yet
    if (!m_texture)
    {
        GLuint texture;
        glCreateTextures(GL_TEXTURE_2D, 1, &texture);
        m_texture = texture;
    }

	// Removed GLEXT_texture_edge_clamp test as it is code since 1.2
	// Removed GLEXT_texture_sRGB test as it is core since 3.0

    // Initialize the texture
	glTextureStorage2D(m_texture, 1, (m_sRgb ? GL_SRGB8_ALPHA8 : GL_RGBA8), m_size.x, m_size.y);

	glTextureParameteri(m_texture, GL_TEXTURE_WRAP_S, m_isRepeated ? GL_REPEAT : GL_CLAMP_TO_EDGE);
	glTextureParameteri(m_texture, GL_TEXTURE_WRAP_T, m_isRepeated ? GL_REPEAT : GL_CLAMP_TO_EDGE);
    glTextureParameteri(m_texture, GL_TEXTURE_MAG_FILTER, m_isSmooth ? GL_LINEAR : GL_NEAREST);
    glTextureParameteri(m_texture, GL_TEXTURE_MIN_FILTER, m_isSmooth ? GL_LINEAR : GL_NEAREST);
    m_cacheId = TextureImpl::getUniqueId();

    m_hasMipmap = false;

    return true;
}


////////////////////////////////////////////////////////////
bool Texture::loadFromFile(const std::filesystem::path& filename, const IntRect& area)
{
    Image image;
    return image.loadFromFile(filename) && loadFromImage(image, area);
}


////////////////////////////////////////////////////////////
bool Texture::loadFromMemory(const void* data, std::size_t size, const IntRect& area)
{
    Image image;
    return image.loadFromMemory(data, size) && loadFromImage(image, area);
}


////////////////////////////////////////////////////////////
bool Texture::loadFromStream(InputStream& stream, const IntRect& area)
{
    Image image;
    return image.loadFromStream(stream) && loadFromImage(image, area);
}


////////////////////////////////////////////////////////////
bool Texture::loadFromImage(const Image& image, const IntRect& area)
{
    // Retrieve the image size
    int width = image.getSize().x;
	int height = image.getSize().y;

    // Load the entire image if the source area is either empty or contains the whole image
    if (area.width == 0 || (area.height == 0) ||
        ((area.left <= 0) && (area.top <= 0) && (area.width >= width) && (area.height >= height)))
    {
        // Load the entire image
        if (create(image.getSize()))
        {
            update(image);

            return true;
        }
        else
        {
            return false;
        }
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
        if (create(Vector2u(rectangle.getSize())))
        {
            const std::uint8_t* pixels = image.getPixelsPtr() + 4 * (rectangle.left + (width * rectangle.top));
			glTextureSubImage2D(m_texture, 0, 0, 0, rectangle.width, rectangle.height, GL_RGBA, GL_UNSIGNED_INT, pixels);
            glTextureParameteri(m_texture, GL_TEXTURE_MIN_FILTER, m_isSmooth ? GL_LINEAR : GL_NEAREST);
            m_hasMipmap = false;

            // By using DSA calls, glFlush is no more required
			// see: https://github.com/fendevel/Guide-to-Modern-OpenGL-Functions#where-is-gltextureimage

            return true;
        }
        else
        {
            return false;
        }
    }
}


////////////////////////////////////////////////////////////
Vector2u Texture::getSize() const
{
    return m_size;
}


////////////////////////////////////////////////////////////
Image Texture::copyToImage() const
{
    // Easy case: empty texture
    if (!m_texture)
        return Image();

    // Create an array of pixels
    std::vector<std::uint8_t> pixels(m_size.x * m_size.y * 4);

    if ((m_size == m_actualSize) && !m_pixelsFlipped)
    {
        // Texture is not padded nor flipped, we can use a direct copy
		glGetTextureImage(m_texture, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels.size(), pixels.data());
    }
    else
    {
        // Texture is either padded or flipped, we have to use a slower algorithm

        // All the pixels will first be copied to a temporary array
        std::vector<std::uint8_t> allPixels(m_actualSize.x * m_actualSize.y * 4);
		glGetTextureImage(m_texture, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels.size(), pixels.data());

        // Then we copy the useful pixels from the temporary array to the final one
        const std::uint8_t* src = allPixels.data();
        std::uint8_t* dst = pixels.data();
        int srcPitch = static_cast<int>(m_actualSize.x * 4);
        const unsigned int dstPitch = m_size.x * 4;

        // Handle the case where source pixels are flipped vertically
        if (m_pixelsFlipped)
        {
            src += static_cast<unsigned int>(srcPitch * static_cast<int>((m_size.y - 1)));
            srcPitch = -srcPitch;
        }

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
void Texture::update(const std::uint8_t* pixels)
{
    // Update the whole texture
    update(pixels, m_size, {0, 0});
}


////////////////////////////////////////////////////////////
void Texture::update(const std::uint8_t* pixels, const Vector2u& size, const Vector2u& dest)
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
        m_cacheId       = TextureImpl::getUniqueId();
    }
}


////////////////////////////////////////////////////////////
void Texture::update(const Texture& texture)
{
    // Update the whole texture
    update(texture, {0, 0});
}


////////////////////////////////////////////////////////////
void Texture::update(const Texture& texture, const Vector2u& dest)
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
		err() << "Cannot copy texture, failed to create a frame buffer object" << std::endl;
		return;
	}

	// Link the source texture to the source frame buffer
	glBindFramebuffer(GL_READ_FRAMEBUFFER, sourceFrameBuffer);
	glFramebufferTexture2D( GL_READ_FRAMEBUFFER,
							GL_COLOR_ATTACHMENT0,
							GL_TEXTURE_2D,
							texture.m_texture,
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
		err() << "Cannot copy texture, failed to link texture to frame buffer" << std::endl;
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
	m_cacheId       = TextureImpl::getUniqueId();
}


////////////////////////////////////////////////////////////
void Texture::update(const Image& image)
{
    // Update the whole texture
    update(image.getPixelsPtr(), image.getSize(), {0, 0});
}


////////////////////////////////////////////////////////////
void Texture::update(const Image& image, const Vector2u& dest)
{
    update(image.getPixelsPtr(), image.getSize(), dest);
}

////////////////////////////////////////////////////////////
void Texture::update(const Vector2u& size, const Vector2u& dest, unsigned int readFrameBufferId)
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
        m_cacheId       = TextureImpl::getUniqueId();
    }
}


////////////////////////////////////////////////////////////
void Texture::setSmooth(bool smooth)
{
    if (smooth != m_isSmooth)
    {
        m_isSmooth = smooth;

        if (m_texture)
        {
            glTextureParameteri(m_texture, GL_TEXTURE_MAG_FILTER, m_isSmooth ? GL_LINEAR : GL_NEAREST);

            if (m_hasMipmap)
            {
                glTextureParameteri(
					m_texture,
					GL_TEXTURE_MIN_FILTER,
					m_isSmooth ? GL_LINEAR_MIPMAP_LINEAR : GL_NEAREST_MIPMAP_LINEAR);
            }
            else
            {
                glTextureParameteri(m_texture, GL_TEXTURE_MIN_FILTER, m_isSmooth ? GL_LINEAR : GL_NEAREST);
            }
        }
    }
}


////////////////////////////////////////////////////////////
bool Texture::isSmooth() const
{
    return m_isSmooth;
}


////////////////////////////////////////////////////////////
void Texture::setSrgb(bool sRgb)
{
    m_sRgb = sRgb;
}


////////////////////////////////////////////////////////////
bool Texture::isSrgb() const
{
    return m_sRgb;
}


////////////////////////////////////////////////////////////
void Texture::setRepeated(bool repeated)
{
    if (repeated != m_isRepeated)
    {
        m_isRepeated = repeated;

        if (m_texture)
        {
			// Removed GLEXT_texture_edge_clamp test as it is code since 1.2
            glTextureParameteri(
				m_texture,
				GL_TEXTURE_WRAP_S,
				m_isRepeated ? GL_REPEAT : GL_CLAMP_TO_EDGE);
            glTextureParameteri(
				m_texture,
				GL_TEXTURE_WRAP_T,
				m_isRepeated ? GL_REPEAT : GL_CLAMP_TO_EDGE);
        }
    }
}


////////////////////////////////////////////////////////////
bool Texture::isRepeated() const
{
    return m_isRepeated;
}


////////////////////////////////////////////////////////////
bool Texture::generateMipmap()
{
    if (!m_texture)
        return false;

	// Removed GLEXT_framebuffer_object test as it is code since 3.0

    glGenerateTextureMipmap(m_texture);
    glTextureParameteri(
		m_texture,
		GL_TEXTURE_MIN_FILTER,
		m_isSmooth ? GL_LINEAR_MIPMAP_LINEAR : GL_NEAREST_MIPMAP_LINEAR);

    m_hasMipmap = true;

    return true;
}


////////////////////////////////////////////////////////////
void Texture::invalidateMipmap()
{
    if (!m_hasMipmap)
        return;
	
    glTextureParameteri(m_texture, GL_TEXTURE_MIN_FILTER, m_isSmooth ? GL_LINEAR : GL_NEAREST);

    m_hasMipmap = false;
}

////////////////////////////////////////////////////////////
unsigned int Texture::getMaximumSize()
{
    GLint value = 0;

	glGetIntegerv(GL_MAX_TEXTURE_SIZE, &value);

	return static_cast<unsigned int>(value);
}


////////////////////////////////////////////////////////////
Texture& Texture::operator=(const Texture& right)
{
    Texture temp(right);

    swap(temp);

    return *this;
}


////////////////////////////////////////////////////////////
void Texture::swap(Texture& right) noexcept
{
    std::swap(m_size, right.m_size);
    std::swap(m_actualSize, right.m_actualSize);
    std::swap(m_texture, right.m_texture);
    std::swap(m_isSmooth, right.m_isSmooth);
    std::swap(m_sRgb, right.m_sRgb);
    std::swap(m_isRepeated, right.m_isRepeated);
    std::swap(m_pixelsFlipped, right.m_pixelsFlipped);
    std::swap(m_fboAttachment, right.m_fboAttachment);
    std::swap(m_hasMipmap, right.m_hasMipmap);

    m_cacheId       = TextureImpl::getUniqueId();
    right.m_cacheId = TextureImpl::getUniqueId();
}


////////////////////////////////////////////////////////////
unsigned int Texture::getNativeHandle() const
{
    return m_texture;
}

////////////////////////////////////////////////////////////
void swap(Texture& left, Texture& right) noexcept
{
    left.swap(right);
}

} // namespace plp
