#include "RawModelBuilder.hpp"

namespace plp
{

bool RawModelBuilder::checkAttribute(Attribute const& attr, unsigned int relativeOffset) {
	if(attr.index == Attribute::DUMMY)
		return true;

	if(attr.index >= RawModel::getMaxVertexAttribs()) {
		std::cerr << "Error: Array attrib index can't be greater than " << RawModel::getMaxVertexAttribs() - 1 << std::endl;
		goto add_attribute_error;
	}
	if(relativeOffset > RawModel::getMaxVertexAttribRelativeOffset()) {
		std::cerr << "Error: Array attrib relative offset can't be greater than " << RawModel::getMaxVertexAttribRelativeOffset() << std::endl;
		goto add_attribute_error;
	}
	if(usedAttributeIndices.contains(attr.index)) {
		std::cerr << "Attribute index " << attr.index << "(Width: " << attr.width << ", Type: " << attr.typeStr() << ")" << " is already used in this VAO." << std::endl;
		goto add_attribute_error;
	}
	return true;
add_attribute_error:
	std::cerr << "Error: Invalid VAO attribute (width = " << attr.width << ", type = " << attr.typeStr() << ", index = " << attr.index << ")" << std::endl;
	return false;
}

bool RawModelBuilder::checkBuffer(SharedBuffer<> const& buffer, GLuint bindingIndex, unsigned int stride)
{
	if(!buffer) {
		std::cerr << "Error: Can't bind a SharedBuffer == nullptr" << std::endl;
		return false;
	}
	if(bindingIndex >= RawModel::getMaxVertexAttribBindings()) {
		std::cerr << "Error: Array attrib binding can't be greater than " << RawModel::getMaxVertexAttribBindings() - 1 << std::endl;
		return false;
	}
	if(stride > RawModel::getMaxVertexAttribStride()) {
		std::cerr << "Error: Array attrib stride can't be greater than " << RawModel::getMaxVertexAttribStride() << std::endl;
		return false;
	}
	return true;
	std::cerr << "Error: Invalid VAO buffer binding (" << "(id = )" << buffer->getID() << ", binding index = " << bindingIndex << ", stride = " << stride << ")" << std::endl;
	return false;
}

RawModelBuilder::RawModelBuilder(std::size_t nbVerticesToDraw, PrimitiveType type, std::size_t patchSize): 
	nbVerticesToDraw(nbVerticesToDraw),
	type(type),
	patchSize(patchSize)
{
}

bool RawModelBuilder::addBuffer(StaticBufferStorage<> &&buffer, Attribute const &attr, unsigned int attribDivisor)
{
	return addBuffer(std::make_shared<StaticBufferStorage<>>(std::forward<StaticBufferStorage<>>(buffer)), attr, attribDivisor);
}

bool RawModelBuilder::addBuffer(SharedBuffer<> const &buffer, Attribute const &attr, unsigned int attribDivisor)
{
	GLuint bindIndex = boundBuffers.size();
	if(!checkBuffer(buffer, bindIndex, attr.getByteSize()))
		return false;
	if(!checkAttribute(attr, bindIndex))
		return false;
	boundBuffers.push_back({ buffer, { attr }, attribDivisor });
	return true;
}

bool RawModelBuilder::addBuffer(StaticBufferStorage<>&& buffer, std::vector<Attribute> const &attribs, unsigned int attribDivisor)
{
	return addBuffer(std::make_shared<StaticBufferStorage<>>(std::forward<StaticBufferStorage<>>(buffer)), attribs, attribDivisor);
}

bool RawModelBuilder::addBuffer(SharedBuffer<> const& buffer, std::vector<Attribute> const& attribs, unsigned int attribDivisor)
{
	GLuint bindIndex = boundBuffers.size();
	GLuint relativeOffset{};
	bool invalidAttribute = false;
	for(auto const& attr : attribs) {
		if(!checkAttribute(attr, relativeOffset))
			invalidAttribute = true;
		relativeOffset += attr.getByteSize();
	}
	if(invalidAttribute)
		return false;
	
	if(!checkBuffer(buffer, bindIndex, relativeOffset))
		return false;

	boundBuffers.push_back({ buffer, attribs, attribDivisor });
	return true;
}

using ElementBuffer = StaticBufferStorage<ELEMENT_ARRAY_BUFFER>;
void RawModelBuilder::setElementBuffer(ElementBuffer&& buffer)
{
	setElementBuffer(std::make_shared<ElementBuffer>(std::forward<ElementBuffer>(buffer)));
}

void RawModelBuilder::setElementBuffer(SharedBuffer<ELEMENT_ARRAY_BUFFER> buffer)
{
	elements = buffer;
}

std::optional<RawModel> RawModelBuilder::create()
{
	RawModel mesh(nbVerticesToDraw, type, patchSize);

	if(elements) {
		glVertexArrayElementBuffer(mesh.id, elements->getID());
		mesh.hasElementBuffer = true;
	}
	else {
		for(unsigned int bindingIndex = 0; bindingIndex < boundBuffers.size(); bindingIndex++) {
			const RawModel::BindingPoint& b = boundBuffers[bindingIndex];
			std::size_t stride = Attribute::computeStride(b.attributes.cbegin(), b.attributes.cend());
			std::size_t minSize = stride * nbVerticesToDraw;
			if(b.attribDivisor == 0 && minSize > b.buffer->getSizeBytes()) {
				std::cerr << "Error: Vertex buffer (" << b.buffer->getSizeBytes() << " bytes)"
					<< " can't be smaller than : buffer stride (" << stride << " bytes)"
					<< " * nb vertices to draw (" << nbVerticesToDraw << ") = " << minSize << " bytes" << std::endl;
				return std::nullopt;
			}
		}
	}
	for(unsigned int bindingIndex = 0; bindingIndex < boundBuffers.size(); bindingIndex++) {
		const RawModel::BindingPoint& b = boundBuffers[bindingIndex];

		unsigned int relativeOffset{};
		for(auto const& attr: b.attributes) {
			if(Attribute::DUMMY != attr.index) {
				glEnableVertexArrayAttrib(mesh.id, attr.index);
				if(Attribute::isInteger(attr.type))
					glVertexArrayAttribIFormat(mesh.id, attr.index, attr.width, attr.type, relativeOffset);
				else if(attr.type == Attribute::DOUBLE)
					glVertexArrayAttribLFormat(mesh.id, attr.index, attr.width, attr.type, relativeOffset);
				else
					glVertexArrayAttribFormat(mesh.id, attr.index, attr.width, attr.type, GL_FALSE, relativeOffset);
				glVertexArrayAttribBinding(mesh.id, attr.index, bindingIndex);
			}
			relativeOffset += attr.getByteSize();
		}
		
		constexpr auto OFFSET = 0;
		glVertexArrayVertexBuffer(mesh.id, bindingIndex, b.buffer->getID(), OFFSET, relativeOffset);
		glVertexArrayBindingDivisor(mesh.id, bindingIndex, b.attribDivisor);
	}
	return mesh;
}

/* std::optional<RawModel> RawModelBuilder::create(
	std::size_t nbVerticesToDraw,
	std::vector<RawModel::BindingPoint> bindingPoints,
	SharedBuffer<ELEMENT_ARRAY_BUFFER> elements,
	PrimitiveType type,
	std::size_t patchSize)
{
	RawModelBuilder builder(nbVerticesToDraw, type, patchSize);
	for(auto const& bindingPoint: bindingPoints) {
		if(!builder.addBuffer(bindingPoint.buffer, bindingPoint.attributes, bindingPoint.attribDivisor))
			return std::nullopt;
	}
	builder.setElementBuffer(elements);
	return builder.create();
} */

std::optional<RawModel> RawModelBuilder::create(
	std::size_t nbVerticesToDraw,
	RawModel::BindingPoint bindingPoint,
	SharedBuffer<ELEMENT_ARRAY_BUFFER> elements,
	PrimitiveType type,
	std::size_t patchSize)
{
	RawModelBuilder builder(nbVerticesToDraw, type, patchSize);
	if(!builder.addBuffer(bindingPoint.buffer, bindingPoint.attributes, bindingPoint.attribDivisor))
		return std::nullopt;
	builder.setElementBuffer(elements);
	return builder.create();
}

void RawModelBuilder::clear()
{
	boundBuffers.clear();
	usedAttributeIndices.clear();
	elements.reset();
}

} // namespace plp
