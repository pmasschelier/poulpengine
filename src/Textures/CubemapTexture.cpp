#include "SFML-based/Image.hpp"
#include "Textures/CubemapTexture.hpp"

namespace plp
{

/* 0x8515	GL_TEXTURE_CUBE_MAP_POSITIVE_X
 * 0x8516	GL_TEXTURE_CUBE_MAP_NEGATIVE_X
 * 0x8517	GL_TEXTURE_CUBE_MAP_POSITIVE_Y
 * 0x8518	GL_TEXTURE_CUBE_MAP_NEGATIVE_Y
 * 0x8519	GL_TEXTURE_CUBE_MAP_POSITIVE_Z
 * 0x851A	GL_TEXTURE_CUBE_MAP_NEGATIVE_Z
 */

bool CubemapTexture::loadFromFiles(std::array<std::filesystem::path, 6> const& filenames)
{
	glm::uvec2 lastSize;
	std::array<plp::Image, 6> images;
    for (unsigned int i = 0 ; i < 6 ; i++) {
        
        if(!images[i].loadFromFile(filenames[i], false))
			return false;
		
		if(i > 0 && lastSize != images[i].getSize()) {
            std::cerr << "Error while loading: " << filenames[i] << std::endl;
			std::cerr << "Reason: all cubemap texture faces must have the same size." << std::endl;
            return false;
		}

		lastSize = images[i].getSize();

	}

	if(!create(lastSize))
		return false;

    for (unsigned int i = 0 ; i < 6 ; i++) {
		glTextureSubImage3D(
			m_texture, 0, 0, 0,
			i,
			lastSize.x, lastSize.y, 1,
			GL_RGBA, GL_UNSIGNED_BYTE,
			images[i].getPixelsPtr()
		);
	}
	
	glTextureParameteri(m_texture, GL_TEXTURE_MIN_FILTER, m_isSmooth ? GL_LINEAR : GL_NEAREST);
	m_hasMipmap = false;
    
    glTextureParameteri(m_texture, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTextureParameteri(m_texture, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTextureParameteri(m_texture, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    return true;
}

bool CubemapTexture::loadFromTileMap(unsigned widthTex, unsigned heightTex, std::array<unsigned, 6> const& index, std::filesystem::path const& filename)
{
    plp::Image image, tile;

    if(!image.loadFromFile(filename))
        return false;

    unsigned uX(image.getSize().x/widthTex), 
        uY(image.getSize().y/heightTex);
	
	if(!create({uX, uY}))
		return false;
    
    for (unsigned int i = 0 ; i < index.size() ; i++) {
        unsigned posXonTex = index[i] % widthTex;
        unsigned posYonTex = index[i] / widthTex;

        if(!tile.copy(image, {}, plp::IntRect({posXonTex*uX, posYonTex*uY}, {uX, uY}), true))
			return false;

		glTextureSubImage3D(
			m_texture, 0, 0, 0, 
			i,
			tile.getSize().x, tile.getSize().y, 1,
			GL_RGBA, GL_UNSIGNED_BYTE,
			tile.getPixelsPtr()
		);
    }

	glTextureParameteri(m_texture, GL_TEXTURE_MIN_FILTER, m_isSmooth ? GL_LINEAR : GL_NEAREST);
	m_hasMipmap = false;

    glTextureParameteri(m_texture, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTextureParameteri(m_texture, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTextureParameteri(m_texture, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    return true;
}

} // namespace plp
