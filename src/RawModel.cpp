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
	hasElementBuffer(std::exchange(right.hasElementBuffer, false))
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
	return *this;
}

RawModel::~RawModel()
{
	glDeleteVertexArrays(1, &id);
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

void RawModel::draw(std::size_t instanceCount, unsigned int baseInstance) const
{
	assert(id);
	// std::cout << "Draw VAO " << id << " type == POINTS: " << (type == POINTS) << " size == " << nbVerticesToDraw << std::endl;
	glBindVertexArray(id);

#ifndef NDEBUG
	if(nbVerticesToDraw == 0)
		std::cerr << "Warning: Attempt to draw 0 elements of VAO n°" << id << std::endl;
#endif

	if(PATCHES == type)
		glPatchParameteri(GL_PATCH_VERTICES, patchSize);
	if(hasElementBuffer)
		glDrawElementsInstancedBaseInstance(type, nbVerticesToDraw, GL_UNSIGNED_INT, nullptr, instanceCount, baseInstance);
	else
		glDrawArraysInstancedBaseInstance(type, 0, nbVerticesToDraw, instanceCount, baseInstance);

	glBindVertexArray(0);
}

void RawModel::draw(TransformFeedbackObject const &tf) const
{
	assert(id);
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