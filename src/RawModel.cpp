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

void RawModel::addBuffer(GLuint vbo, GLuint bindingPoint, GLsizei stride)
{
#ifndef NDEBUG
	if(bindingPoint >= getMaxVertexAttribBindings())
		throw std::runtime_error("Array attrib binding can't be greater than " + std::to_string(getMaxVertexAttribBindings() - 1));
	if(stride > getMaxVertexAttribStride())
		throw std::runtime_error("Array attrib stride can't be greater than " + std::to_string(getMaxVertexAttribStride()));
#endif
	constexpr auto OFFSET = 0;
	glVertexArrayVertexBuffer(id, bindingPoint, vbo, OFFSET, stride);
}

void RawModel::addAttribute(GLuint vboIndex, Attribute const& attrib, GLuint relativeOffset, std::size_t attribDivisor)
{
#ifndef NDEBUG
	if(attrib.index >= getMaxVertexAttribs())
		throw std::runtime_error("Array attrib index can't be greater than " + std::to_string(getMaxVertexAttribBindings() - 1));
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
	if(attribDivisor != 0)
		glVertexArrayBindingDivisor(id, attrib.index, attribDivisor);
}

void RawModel::addBuffer(StaticBufferStorage<> const& buffer, GLuint vboIndex, Attribute const& attrib, std::size_t attribDivisor)
{
	addBuffer(buffer.id, vboIndex, attrib.getByteSize());
	addAttribute(vboIndex, attrib, attribDivisor);
}

void RawModel::addBuffer(StaticBufferStorage<> const& buffer, GLuint vboIndex, std::vector<Attribute> const& attribs, std::size_t attribDivisor)
{
	GLsizei stride = Attribute::computeStride(attribs.begin(), attribs.end());
	addBuffer(buffer.id, vboIndex, stride);
	GLuint relativeOffset{};
	for(auto const& attr : attribs) {
		if(attr.index != Attribute::DUMMY)
			addAttribute(vboIndex, attr, relativeOffset, attribDivisor);
		relativeOffset += attr.getByteSize();
	}
}

bool RawModel::setElementBuffer(StaticBufferStorage<ELEMENT_ARRAY_BUFFER> const &buffer)
{
	hasElementBuffer = true;
	glVertexArrayElementBuffer(id, buffer.id);
	return true;
}

/* bool RawModel::addFloatVertexAttribute(std::span<float> const& attributes, AttributeLayout layout, GLuint size)
{
	StaticBufferStorage storage(attributes);
	if(!storage.getVBO()) return false;

	assert(attributes.size() % size == 0);

	bool ret = addFloatVertexAttribute(storage.getVBO(), attributes.size() / size, layout, size);
	if(!ret) return false;

	return glGetError() == GL_NO_ERROR;
}

bool RawModel::addFloatVertexAttribute(GLuint vbo, GLsizei nb_vertex, AttributeLayout layout, GLuint size)
{
	if(!m_hasElements) {
		assert(m_nb_vertices == 0 || m_nb_vertices == nb_vertex);
		m_nb_vertices = nb_vertex;
	}
	const GLuint vboIndex = layout, attributeIndex = layout;
	addBuffer(vbo, vboIndex, size * sizeof(float));
	glEnableVertexArrayAttrib(m_VAO, attributeIndex);
	glVertexArrayAttribFormat(m_VAO, attributeIndex, size, GL_FLOAT, GL_FALSE, 0);
	glVertexArrayAttribBinding(m_VAO, attributeIndex, vboIndex);
	return glGetError() == GL_NO_ERROR;
}

bool RawModel::addStreamingVertexAttribute(AttributeLayout layout, GLuint size)
{
	auto [it, success] = m_streamingAttributes.try_emplace(layout);
	if(!success) return false;

	const GLuint vboIndex = layout, attributeIndex = layout;
	addBuffer(it->second.getVBO(), vboIndex, size * sizeof(float));
	glEnableVertexArrayAttrib(m_VAO, attributeIndex);
	glVertexArrayAttribFormat(m_VAO, attributeIndex, size, GL_FLOAT, GL_FALSE, 0);
	glVertexArrayAttribBinding(m_VAO, attributeIndex, vboIndex);
	
	return true;
}

bool RawModel::updateStreamingVertexAttribute(std::span<float> const& attributes, AttributeLayout layout)
{
	if(!m_streamingAttributes.contains(layout))
		return false;
	
	if(!m_hasElements) {
		m_nb_vertices = attributes.size();
	}
	m_streamingAttributes[layout].update(attributes);
	return true;
}

bool RawModel::addElementBuffer(std::span<unsigned int> const& elements)
{
	StaticBufferStorage ebo(elements);
	bool ret = addElementBuffer(ebo.getVBO(), elements.size());
	if(!ret) return false;
	return glGetError() == GL_NO_ERROR;
}

bool RawModel::addElementBuffer(GLuint ebo, GLsizei nb_elements)
{
	glVertexArrayElementBuffer(m_VAO, ebo);
	m_hasElements = true;
	m_nb_elements = nb_elements;
	return glGetError() == GL_NO_ERROR;
} */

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

void RawModel::draw() const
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
		glDrawElements(type, nbVerticesToDraw, GL_UNSIGNED_INT, nullptr);
	else
		glDrawArrays(type, 0, nbVerticesToDraw);

	glBindVertexArray(0);
}

void RawModel::draw(TransformFeedbackObject const &tf)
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