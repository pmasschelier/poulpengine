#ifndef TEXTURE2DSTORAGE_HPP
#define TEXTURE2DSTORAGE_HPP

#include "Textures/Texture.hpp"
#include <iostream>

namespace plp
{

template<GLenum T>
class TextureBinder;

template<GLenum T>
class Texture2DStorage : public Texture
{
	
	friend TextureBinder<T>;

	static_assert(
		T == GL_TEXTURE_2D ||
		T == GL_TEXTURE_1D_ARRAY ||
		T == GL_TEXTURE_RECTANGLE ||
		T == GL_TEXTURE_CUBE_MAP,
		"Template parameter T of Texture2DStorage<T> should be a valid OpenGL 2D texture target."
	);

public:

    ////////////////////////////////////////////////////////////
    /// \brief Create the texture
    ///
    /// If this function fails, the texture is left unchanged.
    ///
    /// \param size Width and height of the texture
    ///
    /// \return True if creation was successful
    ///
    ////////////////////////////////////////////////////////////
    [[nodiscard]] bool create(const glm::uvec2& size);

	////////////////////////////////////////////////////////////
    /// \brief Return the size of the texture
    ///
    /// \return Size in pixels
    ///
    ////////////////////////////////////////////////////////////
    [[nodiscard]] glm::uvec2 getSize() const;

	////////////////////////////////////////////////////////////
    /// \brief Swap the contents of this texture with those of another
    ///
    /// \param right Instance to swap with
    ///
    ////////////////////////////////////////////////////////////
	using Texture::swap;
    void swap(Texture2DStorage<T>& right) noexcept;

private:

	GLuint bind(GLuint unit, bool save = false) const;

	void unbind(GLuint unit, GLuint resetValue = 0) const;

protected:

    glm::uvec2 m_size; //!< Public texture size

};

#include "Texture2DStorage.inl"

} // namespace plp


#endif
