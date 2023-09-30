#include "Cube.hpp"

namespace plp {

namespace Cube {

SharedBuffer cubeVBO;
SharedBuffer verticesBO;
SharedBuffer normalsBO;
SharedBuffer elementsBO;

SharedBuffer getCubeVBO()
{
    if(!cubeVBO)
        cubeVBO = std::make_shared<StaticBufferStorage>(std::span(CUBE));
    return cubeVBO;
}

SharedBuffer getVerticesBO()
{
    if(!verticesBO)
        verticesBO = std::make_shared<StaticBufferStorage>(std::span(VERTICES));
    return verticesBO;
}

SharedBuffer getNormalsBO()
{
    if(!normalsBO)
        normalsBO = std::make_shared<StaticBufferStorage>(std::span(NORMALS));
    return normalsBO;
}

SharedBuffer getElementsBO()
{
    if(!elementsBO)
        elementsBO = std::make_shared<StaticBufferStorage>(std::span(INDICES));
    return elementsBO;
}



std::array<float, 72> computeColorsByFace(std::array<glm::vec3, 6> const& colors)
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

std::array<float, 48> computeTexCoords(unsigned widthTex, unsigned heightTex, std::array<unsigned, 6> const& index)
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

std::shared_ptr<RawModel> createColoredCube(std::array<glm::vec3, 6> const& colors)
{
	auto cube = std::make_shared<RawModel>();
	cube->addFloatVertexAttribute(getVerticesBO()->getVBO(), 0, RawModel::POSITIONS);

	auto colorVertices = computeColorsByFace(colors);

	cube->addFloatVertexAttribute(std::span(colorVertices), RawModel::COLORS);
	cube->addElementBuffer(getElementsBO()->getVBO(), INDICES.size());
	return cube;
}

std::shared_ptr<RawModel> createTexturedCube(unsigned widthTex, unsigned heightTex, std::array<unsigned, 6> const& index) {
	auto cube = std::make_shared<RawModel>();
	cube->addFloatVertexAttribute(getVerticesBO()->getVBO(), 0, RawModel::POSITIONS);

	auto uvs = computeTexCoords(widthTex, heightTex, index);

	cube->addFloatVertexAttribute(std::span(uvs), RawModel::UVS, 2);
	cube->addElementBuffer(getElementsBO()->getVBO(), INDICES.size());
	return cube;
}

std::shared_ptr<RawModel> createNudeCube()
{
	static std::shared_ptr<RawModel> cube;
	if(cube) return cube;
	cube = std::make_shared<RawModel>();
	cube->addFloatVertexAttribute(getCubeVBO()->getVBO(), CUBE.size() / 3, RawModel::POSITIONS, 3);
	return cube;
}

}

}