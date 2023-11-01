#include "RawModel.hpp"

#include <utility>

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

void RawModel::addBuffer(GLuint vbo, GLuint bindingPoint, GLsizei stride, unsigned int divisor)
{
#ifndef NDEBUG
	if(bindingPoint >= getMaxVertexAttribBindings())
		throw std::runtime_error("Array attrib binding can't be greater than " + std::to_string(getMaxVertexAttribBindings() - 1));
	if(stride > getMaxVertexAttribStride())
		throw std::runtime_error("Array attrib stride can't be greater than " + std::to_string(getMaxVertexAttribStride()));
#endif
	constexpr auto OFFSET = 0;
	glVertexArrayVertexBuffer(id, bindingPoint, vbo, OFFSET, stride);
	glVertexArrayBindingDivisor(id, bindingPoint, divisor);
}

void RawModel::addAttribute(GLuint vboIndex, Attribute const& attrib, GLuint relativeOffset)
{
#ifndef NDEBUG
	if(attrib.index >= getMaxVertexAttribs())
		throw std::runtime_error("Array attrib index can't be greater than " + std::to_string(getMaxVertexAttribs() - 1));
	if(relativeOffset > getMaxVertexAttribRelativeOffset())
		throw std::runtime_error("Array attrib relative offset can't be greater than " + std::to_string(getMaxVertexAttribRelativeOffset()));
#endif
	glEnableVertexArrayAttrib(id, attrib.index);
	if(Attribute::isInteger(attrib.type))
		glVertexArrayAttribIFormat(id, attrib.index, attrib.width, attrib.type, relativeOffset);
	else if(attrib.type == Attribute::DOUBLE)
		glVertexArrayAttribLFormat(id, attrib.index, attrib.width, attrib.type, relativeOffset);
	else
		glVertexArrayAttribFormat(id, attrib.index, attrib.width, attrib.type, GL_FALSE, relativeOffset);
	glVertexArrayAttribBinding(id, attrib.index, vboIndex);
}

void RawModel::addBuffer(StaticBufferStorage<>&& buffer, Attribute const &attrib, unsigned int attribDivisor)
{
	return addBuffer(std::make_shared<StaticBufferStorage<>>(std::forward<StaticBufferStorage<>>(buffer)), attrib, attribDivisor);
}


void RawModel::addBuffer(SharedBuffer<> const& buffer, Attribute const& attrib, unsigned int attribDivisor)
{
	GLuint vboIndex = boundBuffers.size();
	addBuffer(buffer->id, vboIndex, attrib.getByteSize(), attribDivisor);
	addAttribute(vboIndex, attrib);
	boundBuffers.push_back(buffer);
}

void RawModel::addBuffer(StaticBufferStorage<>&& buffer, std::vector<Attribute> const &attribs, unsigned int attribDivisor)
{
	return addBuffer(std::make_shared<StaticBufferStorage<>>(std::forward<StaticBufferStorage<>>(buffer)), attribs, attribDivisor);
}

void RawModel::addBuffer(SharedBuffer<> const& buffer, std::vector<Attribute> const& attribs, unsigned int attribDivisor)
{
	GLuint vboIndex = boundBuffers.size();
	GLsizei stride = Attribute::computeStride(attribs.begin(), attribs.end());
	addBuffer(buffer->id, vboIndex, stride, attribDivisor);
	GLuint relativeOffset{};
	for(auto& attr : attribs) {
		if(attr.index != Attribute::DUMMY) {
			addAttribute(vboIndex, attr, relativeOffset);
			attributes.push_back(attr);
		}
		relativeOffset += attr.getByteSize();
	}
	boundBuffers.push_back(buffer);
}

using ElementBuffer = StaticBufferStorage<ELEMENT_ARRAY_BUFFER>;
bool RawModel::setElementBuffer(ElementBuffer&& buffer)
{
	return setElementBuffer(std::make_shared<ElementBuffer>(std::forward<ElementBuffer>(buffer)));
}

bool RawModel::setElementBuffer(SharedBuffer<ELEMENT_ARRAY_BUFFER> buffer)
{
	hasElementBuffer = true;
	elements = buffer;
	glVertexArrayElementBuffer(id, buffer->id);
	return true;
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

std::optional<std::pair<unsigned int, Attribute>> RawModel::getAttribute(unsigned int index) const {
	GLint bindingPoint{}, enabled{}, size{}, stride{}, type{}, normalized{}, integer{}, divisor{};

	glGetVertexArrayIndexediv(id, index, GL_VERTEX_ATTRIB_ARRAY_ENABLED, &enabled);
	if(!enabled) {
		glBindVertexArray(0);
		return std::nullopt;
	}

	glGetVertexArrayIndexediv(id, index, GL_VERTEX_ATTRIB_ARRAY_BUFFER_BINDING /* GL_VERTEX_BINDING_BUFFER */ , &bindingPoint);
	glGetVertexArrayIndexediv(id, index, GL_VERTEX_ATTRIB_ARRAY_SIZE, &size);
	// glGetVertexArrayIndexediv(id, index, GL_VERTEX_ATTRIB_ARRAY_STRIDE, &stride);
	glGetVertexArrayIndexediv(id, index, GL_VERTEX_ATTRIB_ARRAY_TYPE, &type);
	// glGetVertexArrayIndexediv(id, index, GL_VERTEX_ATTRIB_ARRAY_NORMALIZED, &normalized);
	// glGetVertexArrayIndexediv(id, index, GL_VERTEX_ATTRIB_ARRAY_INTEGER, &integer);
	// glGetVertexArrayIndexediv(id, index, GL_VERTEX_ATTRIB_ARRAY_LONG, &long);

	return std::make_pair(bindingPoint, Attribute {
		.type = static_cast<Attribute::Type>(type),
		.width = static_cast<Attribute::Width>(size),
		.index = index
	});
}

void RawModel::printAttributes() const {
	/* for(auto attr : attributes) {
		std::cout << "Attribute " << attr.index << ": bindingPoint = " << attr.first << ", size = " << attr.second.width << ", type = " << attr.second.type << std::endl;
	} */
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