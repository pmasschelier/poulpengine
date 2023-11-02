#include "RawModel.hpp"

#include <utility>
#include <ranges>

namespace plp {

RawModel::RawModel(std::size_t nbVerticesToDraw, PrimitiveType type, std::size_t patchSize) : 
	nbVerticesToDraw(nbVerticesToDraw), type(type), patchSize(patchSize)
{
	if(type == PATCHES && patchSize == 0)
		throw std::runtime_error("Error: when creating a RawModel with type == PATCHES patchSize should be larger than 0.");
	glCreateVertexArrays(1, &id);
}

RawModel::RawModel(RawModel &&right) noexcept : 
	id(std::exchange(right.id, 0)),
	nbVerticesToDraw(std::exchange(right.nbVerticesToDraw, 0)),
	type(std::exchange(right.type, TRIANGLES)),
	patchSize(std::exchange(right.patchSize, 0)),
	hasElementBuffer(std::exchange(right.hasElementBuffer, false)),
	isPatches(std::exchange(right.isPatches, false))
{

}

////////////////////////////////////////////////////////////
RawModel& RawModel::operator=(RawModel&& right) noexcept
{
	// Catch self-moving.
	if (&right == this)
		return *this;

	// Move old to new.
	id 					= std::exchange(right.id, 0);
	nbVerticesToDraw	= std::exchange(right.nbVerticesToDraw, 0);
	type 				= std::exchange(right.type, TRIANGLES);
	patchSize 			= std::exchange(right.patchSize, 0);
	hasElementBuffer 	= std::exchange(right.hasElementBuffer, false);
	isPatches 			= std::exchange(right.isPatches, false);
	return *this;
}

RawModel::~RawModel()
{
	glDeleteVertexArrays(1, &id);
}

bool RawModel::checkAttributeIndex(unsigned index) const
{
	if(index == Attribute::DUMMY)
		return true;
	if(index >= getMaxVertexAttribs()) {
		std::cerr << "Error: Array attrib index can't be greater than " << getMaxVertexAttribs() - 1 << std::endl;
		return false;
	}
	auto it = std::find_if(attributes.cbegin(), attributes.cend(), 
		[index](auto const& attr) { return index == attr.second.index; }
	);
	if(it != attributes.end()) {
		std::cerr << "Attribute index " << it->second.index << "(Width: " << it->second.width << ", Type: " << it->second.typeStr() << ")" << " is already used in VAO n°" << id << std::endl;
		return false;
	}
	return true;
}

bool RawModel::addBuffer(GLuint vbo, GLuint bindingPoint, unsigned int stride, unsigned int divisor)
{
#ifndef NDEBUG
	if(bindingPoint >= getMaxVertexAttribBindings()) {
		std::cerr << "Array attrib binding can't be greater than " << getMaxVertexAttribBindings() - 1 << std::endl;
		return false;
	}
	if(stride > getMaxVertexAttribStride()) {
		std::cerr << "Array attrib stride can't be greater than " << getMaxVertexAttribStride() << std::endl;
		return false;
	}
#endif
	constexpr auto OFFSET = 0;
	glVertexArrayVertexBuffer(id, bindingPoint, vbo, OFFSET, stride);
	glVertexArrayBindingDivisor(id, bindingPoint, divisor);
	return true;
}

bool RawModel::addAttribute(GLuint vboIndex, Attribute const& attrib, GLuint relativeOffset)
{
	if(attrib.index == Attribute::DUMMY)
		return true;
#ifndef NDEBUG
	if(!checkAttributeIndex(attrib.index)) {
		std::cerr << "Error: Invalid VBO attribute (width = " << attrib.width << ", type = " << attrib.typeStr() << ", index = " << attrib.index << ")" << std::endl;
		return false;
	}
	if(relativeOffset > getMaxVertexAttribRelativeOffset()) {
		std::cerr << "Error: Array attrib relative offset can't be greater than " << getMaxVertexAttribRelativeOffset() << std::endl;
		return false;
	}
#endif
	glEnableVertexArrayAttrib(id, attrib.index);
	if(Attribute::isInteger(attrib.type))
		glVertexArrayAttribIFormat(id, attrib.index, attrib.width, attrib.type, relativeOffset);
	else if(attrib.type == Attribute::DOUBLE)
		glVertexArrayAttribLFormat(id, attrib.index, attrib.width, attrib.type, relativeOffset);
	else
		glVertexArrayAttribFormat(id, attrib.index, attrib.width, attrib.type, GL_FALSE, relativeOffset);
	glVertexArrayAttribBinding(id, attrib.index, vboIndex);
	attributes.emplace(vboIndex, attrib);
	return true;
}

bool RawModel::addBuffer(StaticBufferStorage<>&& buffer, Attribute const &attrib, unsigned int attribDivisor)
{
	return addBuffer(std::make_shared<StaticBufferStorage<>>(std::forward<StaticBufferStorage<>>(buffer)), attrib, attribDivisor);
}


bool RawModel::addBuffer(SharedBuffer<> const& buffer, Attribute const& attrib, unsigned int attribDivisor)
{
	GLuint vboIndex = boundBuffers.size();
	if(!addBuffer(buffer->id, vboIndex, attrib.getByteSize(), attribDivisor))
		return false;
	if(!addAttribute(vboIndex, attrib))
		return false;
	boundBuffers.push_back(buffer);
	return true;
}

bool RawModel::addBuffer(StaticBufferStorage<>&& buffer, std::vector<Attribute> const &attribs, unsigned int attribDivisor)
{
	return addBuffer(std::make_shared<StaticBufferStorage<>>(std::forward<StaticBufferStorage<>>(buffer)), attribs, attribDivisor);
}

bool RawModel::addBuffer(SharedBuffer<> const& buffer, std::vector<Attribute> const& attribs, unsigned int attribDivisor)
{
	bool alreadyUsed = false;
	for(auto const& attr : attribs) {
		if(!checkAttributeIndex(attr.index)) {
			std::cerr << "Error: Invalid VBO attribute (width = " << attr.width << ", type = " << attr.typeStr() << ", index = " << attr.index << ")" << std::endl;
			alreadyUsed = true;
		}
	}
	if(alreadyUsed)
		return false;
	
	GLuint vboIndex = boundBuffers.size();
	GLsizei stride = Attribute::computeStride(attribs.begin(), attribs.end());
	if(!addBuffer(buffer->id, vboIndex, stride, attribDivisor))
		return false;
	boundBuffers.push_back(buffer);
	
	GLuint relativeOffset{};
	for(auto& attr : attribs) {
		addAttribute(vboIndex, attr, relativeOffset);
		relativeOffset += attr.getByteSize();
	}
	boundBuffers.push_back(buffer);
	return true;
}

using ElementBuffer = StaticBufferStorage<ELEMENT_ARRAY_BUFFER>;
void RawModel::setElementBuffer(ElementBuffer&& buffer)
{
	setElementBuffer(std::make_shared<ElementBuffer>(std::forward<ElementBuffer>(buffer)));
}

void RawModel::setElementBuffer(SharedBuffer<ELEMENT_ARRAY_BUFFER> buffer)
{
	hasElementBuffer = true;
	elements = buffer;
	glVertexArrayElementBuffer(id, buffer->id);
}

void RawModel::setNbVerticesToDraw(std::size_t nb)
{
	nbVerticesToDraw = nb;
}

std::size_t RawModel::getNbVerticesToDraw() const
{
	return nbVerticesToDraw;
}

PrimitiveType RawModel::getType() const
{
	return type;
}

GLuint RawModel::getID() const
{
	return id;
}

void RawModel::draw(std::size_t instanceCount) const
{

	// std::cout << "Draw VAO " << id << " type == POINTS: " << (type == POINTS) << " size == " << nbVerticesToDraw << std::endl;
	glBindVertexArray(id);

#ifndef NDEBUG
	if(nbVerticesToDraw == 0)
		std::cerr << "Warning: Attempt to draw 0 elements of VAO n°" << id << std::endl;
#endif

	if(PATCHES == type)
		glPatchParameteri(GL_PATCH_VERTICES, patchSize);
	if(hasElementBuffer)
		glDrawElementsInstanced(type, nbVerticesToDraw, GL_UNSIGNED_INT, nullptr, instanceCount);
	else
		glDrawArraysInstanced(type, 0, nbVerticesToDraw, instanceCount);

	glBindVertexArray(0);
}

void RawModel::draw(TransformFeedbackObject const &tf) const
{
	// std::cout << "Draw XFB VAO " << id << " type == POINTS: " << (type == POINTS) << " size == " << nbVerticesToDraw << std::endl;
	glBindVertexArray(id);
	glDrawTransformFeedback(type, tf.getID());
	glBindVertexArray(0);
}

GLuint RawModel::getMaxVertexAttribs()
{
	static GLint value = -1;
	if(value == -1)
		glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &value);
	return static_cast<GLuint>(value);
}

GLuint RawModel::getMaxVertexAttribBindings()
{
	static GLint value = -1;
	if(value == -1)
		glGetIntegerv(GL_MAX_VERTEX_ATTRIB_BINDINGS, &value);
	return static_cast<GLuint>(value);
}

GLuint RawModel::getMaxVertexAttribStride()
{
	static GLint value = -1;
	if(value == -1)
		glGetIntegerv(GL_MAX_VERTEX_ATTRIB_STRIDE, &value);
	return static_cast<GLuint>(value);
}

GLuint RawModel::getMaxVertexAttribRelativeOffset()
{
	static GLint value = -1;
	if(value == -1)
		glGetIntegerv(GL_MAX_VERTEX_ATTRIB_RELATIVE_OFFSET, &value);
	return static_cast<GLuint>(value);
}

}