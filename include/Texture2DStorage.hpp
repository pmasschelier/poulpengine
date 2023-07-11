#ifndef TEXTURE2DSTORAGE_HPP
#define TEXTURE2DSTORAGE_HPP

#include "Texture.hpp"
#include <iostream>

namespace plp
{

template<GLenum T>
class Texture2DStorage : public Texture<T>
{
	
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

protected:

	using Texture<T>::m_pixelsFlipped;
	using Texture<T>::m_fboAttachment;
	using Texture<T>::m_hasMipmap;
	using Texture<T>::m_texture;


    glm::uvec2 m_size; //!< Public texture size

};

#include "Texture2DStorage.inl"

} // namespace plp


#endif