
////////////////////////////////////////////////////////////
template<GLenum T>
bool Texture2DStorage<T>::create(const glm::uvec2& size)
{
	if(glIsTexture(m_texture))
		glDeleteTextures(1, &m_texture);
	glCreateTextures(T, 1, &m_texture);

    // Check if texture parameters are valid before creating it
    if ((size.x == 0) || (size.y == 0))
    {
        std::cerr << "Failed to create texture, invalid size (" << size.x << "x" << size.y << ")" << std::endl;
        return false;
    }

    // Check the maximum texture size
    const unsigned int maxSize = Texture::getMaximumSize();
    if ((size.x > maxSize) || (size.y > maxSize))
    {
        std::cerr	<< "Failed to create texture, its internal size is too high "
        			<< "(" << size.x << "x" << size.y << ", "
            		<< "maximum is " << maxSize << "x" << maxSize << ")" << std::endl;
        return false;
    }

    // All the validity checks passed, we can store the new texture settings
    m_size          = size;
    m_pixelsFlipped = false;
    m_fboAttachment = false;

    // Initialize the texture
	GLenum internalFormat = Texture::isSrgb() ? GL_SRGB8_ALPHA8 : GL_RGBA8;
	glTextureStorage2D(m_texture, 1, internalFormat, m_size.x, m_size.y);

	GLint wrap = Texture::isRepeated() ? GL_REPEAT : GL_CLAMP_TO_EDGE;
	GLint filter = Texture::isSmooth() ? GL_LINEAR : GL_NEAREST;
	glTextureParameteri(m_texture, GL_TEXTURE_WRAP_S, wrap);
	glTextureParameteri(m_texture, GL_TEXTURE_WRAP_T, wrap);
    glTextureParameteri(m_texture, GL_TEXTURE_MAG_FILTER, filter);
    glTextureParameteri(m_texture, GL_TEXTURE_MIN_FILTER, filter);

    m_hasMipmap = false;

    return true;
}

////////////////////////////////////////////////////////////
template<GLenum T>
glm::uvec2 Texture2DStorage<T>::getSize() const
{
	return m_size;
}

////////////////////////////////////////////////////////////
template<GLenum T>
void Texture2DStorage<T>::swap(Texture2DStorage<T>& right) noexcept
{
	Texture::swap(right);
	std::swap(m_size, right.m_size);
}

////////////////////////////////////////////////////////////
template<GLenum T>
GLuint Texture2DStorage<T>::bind(GLuint unit, bool save) const
{
	GLint current{};
	if(save) {
		GLint current_unit;
		glGetIntegerv(GL_ACTIVE_TEXTURE, &current_unit);
		glActiveTexture(unit);
		glGetIntegerv(T, &current);
		glActiveTexture(current_unit);
	}
	glBindTextureUnit(unit, m_texture);
	return current;
}

////////////////////////////////////////////////////////////
template<GLenum T>
void Texture2DStorage<T>::unbind(GLuint unit, GLuint resetValue) const
{
	glBindTextureUnit(unit, resetValue);
}