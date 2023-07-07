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

std::array<float, 72> Cube::computeTexCoords(unsigned widthTex, unsigned heightTex, std::array<unsigned, 6> const& index)
{
    std::array<float, 72> texCoords = std::array<float, 72>();

    float uX(1/(float)widthTex), uY(1/(float)heightTex);

    for(unsigned i=0; i<6; i++) {
        unsigned posXonTex = index[i] % widthTex;
        unsigned posYonTex = index[i] / widthTex;

        // Premier triangle (celui du bas : les deux premiers sommets sont l'arrete vers -x -y)
        texCoords[12*i + 0] = (posXonTex) * uX;
        texCoords[12*i + 1] = (posYonTex + 1) * uY;
        
        texCoords[12*i + 2] = (posXonTex + 1) * uX;
        texCoords[12*i + 3] = (posYonTex + 1) * uY;
        
        texCoords[12*i + 4] = (posXonTex + 1) * uX;
        texCoords[12*i + 5] = (posYonTex) * uY;


        // Second triangle (celui du haut : les deux premiers sommets sont l'arrete vers +x +y)
        texCoords[12*i + 6] = (posXonTex + 1) * uX;
        texCoords[12*i + 7] = (posYonTex) * uY;
        
        texCoords[12*i + 8] = (posXonTex) * uX;
        texCoords[12*i + 9] = (posYonTex) * uY;
        
        texCoords[12*i + 10] = (posXonTex) * uX;
        texCoords[12*i + 11] = (posYonTex + 1) * uY;
    }

    return texCoords;
}

std::shared_ptr<Cube> Cube::createColoredCube()
{
	std::shared_ptr<Cube> cube(new Cube());
	cube->addVertexAttribute(getVerticesBO(), RawModel::POSITIONS);

	auto colors = computeColorsByFace({{
		{ 1.0, 0.0, 0.0 },
		{ 0.0, 1.0, 0.0 },
		{ 0.0, 0.0, 1.0 },
		{ 1.0, 1.0, 0.0 },
		{ 1.0, 0.0, 1.0 },
		{ 0.0, 1.0, 1.0 }
	}});

	cube->addVertexAttribute(std::span(colors), RawModel::COLORS);
	cube->addElementBuffer(getElementsBO(), INDICES.size());
	return cube;
}

}