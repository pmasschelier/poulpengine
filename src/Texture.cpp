#include "Texture.hpp"

#include <iostream>
#include <utility>

namespace plp {

////////////////////////////////////////////////////////////
TextureBase::~TextureBase()
{
	// Destroy the OpenGL texture
	glDeleteTextures(1, &m_texture);
}

////////////////////////////////////////////////////////////
TextureBase::TextureBase(TextureBase&& right) noexcept :
m_texture(std::exchange(right.m_texture, 0)),
m_isSmooth(std::exchange(right.m_isSmooth, false)),
m_sRgb(std::exchange(right.m_sRgb, false)),
m_isRepeated(std::exchange(right.m_isRepeated, false)),
m_fboAttachment(std::exchange(right.m_fboAttachment, false))
{
}

////////////////////////////////////////////////////////////
TextureBase& TextureBase::operator=(TextureBase&& right) noexcept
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
	m_texture		= std::exchange(right.m_texture, 0);
	m_isSmooth		= std::exchange(right.m_isSmooth, false);
	m_sRgb			= std::exchange(right.m_sRgb, false);
	m_isRepeated	= std::exchange(right.m_isRepeated, false);
	m_fboAttachment = std::exchange(right.m_fboAttachment, false);
	return *this;
}

////////////////////////////////////////////////////////////
void TextureBase::setSmooth(bool smooth)
{
	if (smooth == m_isSmooth)
		return;
	
	m_isSmooth = smooth;

	if(!m_texture)
		return;
	
	glTextureParameteri(m_texture, GL_TEXTURE_MAG_FILTER, m_isSmooth ? GL_LINEAR : GL_NEAREST);
	GLint param;
	if(m_hasMipmap)
		param = m_isSmooth ? GL_LINEAR_MIPMAP_LINEAR : GL_NEAREST_MIPMAP_LINEAR;
	else
		param = m_isSmooth ? GL_LINEAR : GL_NEAREST;
	
	glTextureParameteri(m_texture, GL_TEXTURE_MIN_FILTER, param);
}


////////////////////////////////////////////////////////////
bool TextureBase::isSmooth() const
{
	return m_isSmooth;
}


////////////////////////////////////////////////////////////
void TextureBase::setSrgb(bool sRgb)
{
	m_sRgb = sRgb;
}


////////////////////////////////////////////////////////////
bool TextureBase::isSrgb() const
{
	return m_sRgb;
}


////////////////////////////////////////////////////////////
void TextureBase::setRepeated(bool repeated)
{
	if(repeated == m_isRepeated)
		return;
	
	m_isRepeated = repeated;

	if(!m_texture)
		return;
		
	GLint param =  m_isRepeated ? GL_REPEAT : GL_CLAMP_TO_EDGE;
	glTextureParameteri(m_texture, GL_TEXTURE_WRAP_S, param);
	glTextureParameteri(m_texture, GL_TEXTURE_WRAP_T, param);
}


////////////////////////////////////////////////////////////
bool TextureBase::isRepeated() const
{
	return m_isRepeated;
}


////////////////////////////////////////////////////////////
bool TextureBase::generateMipmap()
{
	if (!m_texture)
		return false;

	glGenerateTextureMipmap(m_texture);
	GLint param = m_isSmooth ? GL_LINEAR_MIPMAP_LINEAR : GL_NEAREST_MIPMAP_LINEAR;
	glTextureParameteri(m_texture, GL_TEXTURE_MIN_FILTER, param);

	m_hasMipmap = true;

	return true;
}


////////////////////////////////////////////////////////////
unsigned int TextureBase::getMaximumSize()
{
	GLint value = 0;

	glGetIntegerv(GL_MAX_TEXTURE_SIZE, &value);

	return static_cast<unsigned int>(value);
}


////////////////////////////////////////////////////////////
void TextureBase::swap(TextureBase& right) noexcept
{
	std::swap(m_texture, right.m_texture);
	std::swap(m_isSmooth, right.m_isSmooth);
	std::swap(m_sRgb, right.m_sRgb);
	std::swap(m_isRepeated, right.m_isRepeated);
	std::swap(m_pixelsFlipped, right.m_pixelsFlipped);
	std::swap(m_fboAttachment, right.m_fboAttachment);
	std::swap(m_hasMipmap, right.m_hasMipmap);
}


////////////////////////////////////////////////////////////
unsigned int TextureBase::getNativeHandle() const
{
	return m_texture;
}

////////////////////////////////////////////////////////////
void swap(TextureBase& left, TextureBase& right) noexcept
{
	left.swap(right);
}

}