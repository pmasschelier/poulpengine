#include "Plane.hpp"

namespace plp
{

namespace Plane
{

SharedBuffer verticesBO;
SharedBuffer normalsBO;
SharedBuffer elementsBO;
SharedBuffer texcoordsBO;

SharedBuffer getVerticesBO()
{
	if(!normalsBO)
		normalsBO = std::make_shared<StaticBufferStorage>(std::span(VERTICES));
	return normalsBO;
}

SharedBuffer getNormalsBO()
{
	if(!verticesBO)
		verticesBO = std::make_shared<StaticBufferStorage>(std::span(NORMALS));
	return verticesBO;
}

SharedBuffer getElementsBO()
{
	if(!elementsBO)
		elementsBO = std::make_shared<StaticBufferStorage>(std::span(INDICES));
	return elementsBO;
}

SharedBuffer getTexcoordsBO()
{
	if(!texcoordsBO)
		texcoordsBO = std::make_shared<StaticBufferStorage>(std::span(UVS));
	return texcoordsBO;
}

SharedRawModel sharedPlane;

SharedRawModel getTexturedPlane()
{
	if(!sharedPlane) {
		sharedPlane = std::make_shared<RawModel>();
		sharedPlane->addFloatVertexAttribute(getVerticesBO()->getVBO(), 0, RawModel::POSITIONS);
		sharedPlane->addFloatVertexAttribute(getNormalsBO()->getVBO(), 0, RawModel::NORMALS);
		sharedPlane->addFloatVertexAttribute(getTexcoordsBO()->getVBO(), 0, RawModel::UVS, 2);
		sharedPlane->addElementBuffer(getElementsBO()->getVBO(), INDICES.size());
	}
	return sharedPlane;
}

} // namespace Plane

} // namespace plp