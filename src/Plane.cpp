#include "Plane.hpp"

namespace plp
{

namespace Plane
{

SharedBuffer<> verticesBO;
SharedBuffer<> normalsBO;
SharedBuffer<ELEMENT_ARRAY_BUFFER> elementsBO;
SharedBuffer<> texcoordsBO;

SharedBuffer<> getVerticesBO()
{
	if(!normalsBO)
		normalsBO = std::make_shared<StaticBufferStorage<>>(std::span(VERTICES));
	return normalsBO;
}

SharedBuffer<> getNormalsBO()
{
	if(!verticesBO)
		verticesBO = std::make_shared<StaticBufferStorage<>>(std::span(NORMALS));
	return verticesBO;
}

SharedBuffer<ELEMENT_ARRAY_BUFFER> getElementsBO()
{
	if(!elementsBO)
		elementsBO = std::make_shared<StaticBufferStorage<ELEMENT_ARRAY_BUFFER>>(std::span(INDICES));
	return elementsBO;
}

SharedBuffer<> getTexcoordsBO()
{
	if(!texcoordsBO)
		texcoordsBO = std::make_shared<StaticBufferStorage<>>(std::span(UVS));
	return texcoordsBO;
}

SharedRawModel sharedPlane;

SharedRawModel getTexturedPlane()
{
	if(!sharedPlane) {
		sharedPlane = std::make_shared<RawModel>(INDICES.size());
		sharedPlane->addBuffer(*getVerticesBO(), 0, { Attribute::FLOAT, Attribute::VEC3, Attribute::POSITIONS });
		sharedPlane->addBuffer(*getNormalsBO(), 1, { Attribute::FLOAT, Attribute::VEC3, Attribute::NORMALS });
		sharedPlane->addBuffer(*getTexcoordsBO(), 2, { Attribute::FLOAT, Attribute::VEC2, Attribute::UVS });
		sharedPlane->setElementBuffer(*getElementsBO());
	}
	return sharedPlane;
}

} // namespace Plane

} // namespace plp