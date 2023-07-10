#include "Cube.hpp"

namespace plp {

Cube::VBO::VBO(GLenum type) : m_type(type), id(0), loaded(false) {}

Cube::VBO::~VBO()
{
    if(glIsBuffer(id) == GL_TRUE)
        glDeleteBuffers(1, &id);
}

template <typename T, std::size_t N>
void Cube::VBO::load(std::array<T, N> data)
{
    if(glIsBuffer(id) == GL_TRUE)
        glDeleteBuffers(1, &id);
    
    // Génère un buffer, stock l'indice du buffer dans m_vertexbuffer
    glCreateBuffers(1, &id);
	glNamedBufferData(id, data.size() * sizeof(T), &data[0], GL_STATIC_DRAW);

    loaded = true;
}

bool Cube::VBO::isLoaded() const {
    return loaded;
}

GLuint Cube::VBO::getID() const {
    return id;
}

Cube::VBO Cube::cubeVBO;
Cube::VBO Cube::verticesBO;
Cube::VBO Cube::normalsBO;
Cube::VBO Cube::elementsBO(GL_ELEMENT_ARRAY_BUFFER);

GLuint Cube::getCubeVBO()
{
    if(!cubeVBO.isLoaded())
        cubeVBO.load(Cube::CUBE);
    return cubeVBO.getID();
}

GLuint Cube::getVerticesBO()
{
    if(!verticesBO.isLoaded())
        verticesBO.load(Cube::VERTICES);
    return verticesBO.getID();
}

GLuint Cube::getNormalsBO()
{
    if(!normalsBO.isLoaded())
        normalsBO.load(Cube::NORMALS);
    return normalsBO.getID();
}

GLuint Cube::getElementsBO()
{
    if(!elementsBO.isLoaded())
        elementsBO.load(Cube::INDICES);
    return elementsBO.getID();
}



std::array<float, 72> Cube::computeColorsByFace(std::array<glm::vec3, 6> const& colors)
{
    std::array<float, 72> mapped_colors;

    for(unsigned i = 0; i < 6; i++) {
        for(unsigned j = 0; j < 4; j++) {
            mapped_colors[i*12 + j*3 + 0] = colors[i].r;
            mapped_colors[i*12 + j*3 + 1] = colors[i].g;
            mapped_colors[i*12 + j*3 + 2] = colors[i].b;
        }
    }

    return mapped_colors;
}

std::array<float, 48> Cube::computeTexCoords(unsigned widthTex, unsigned heightTex, std::array<unsigned, 6> const& index)
{
    std::array<float, 48> texCoords;

    float uX(1/(float)widthTex), uY(1/(float)heightTex);

    for(unsigned i=0; i<6; i++) {
        unsigned posXonTex = index[i] % widthTex;
        unsigned posYonTex = index[i] / widthTex;

        texCoords[8*i + 0] = (posXonTex) * uX;
        texCoords[8*i + 1] = (posYonTex + 1) * uY;
        
        texCoords[8*i + 2] = (posXonTex + 1) * uX;
        texCoords[8*i + 3] = (posYonTex + 1) * uY;
        
        texCoords[8*i + 4] = (posXonTex + 1) * uX;
        texCoords[8*i + 5] = (posYonTex) * uY;
        
        texCoords[8*i + 6] = (posXonTex) * uX;
        texCoords[8*i + 7] = (posYonTex) * uY;
    }

    return texCoords;
}

std::shared_ptr<Cube> Cube::createColoredCube(std::array<glm::vec3, 6> const& colors)
{
	std::shared_ptr<Cube> cube(new Cube());
	cube->addFloatVertexAttribute(getVerticesBO(), RawModel::POSITIONS);

	auto colorVertices = computeColorsByFace(colors);

	cube->addFloatVertexAttribute(std::span(colorVertices), RawModel::COLORS);
	cube->addElementBuffer(getElementsBO(), INDICES.size());
	return cube;
}

std::shared_ptr<Cube> Cube::createTexturedCube(unsigned widthTex, unsigned heightTex, std::array<unsigned, 6> const& index) {
	std::shared_ptr<Cube> cube(new Cube());
	cube->addFloatVertexAttribute(getVerticesBO(), RawModel::POSITIONS);

	auto uvs = computeTexCoords(widthTex, heightTex, index);

	cube->addFloatVertexAttribute(std::span(uvs), RawModel::UVS, 2);
	cube->addElementBuffer(getElementsBO(), INDICES.size());
	return cube;
}

}