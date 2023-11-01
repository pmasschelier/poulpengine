#ifndef RAWMODEL_HPP
#define RAWMODEL_HPP

#include "Attribute.hpp"
#include "StaticBufferStorage.hpp"
#include "StreamingBufferObject.hpp"
#include "TransformFeedbackObject.hpp"
#include "Utils.hpp"

#include <cassert>
#include <iostream>
#include <set>

namespace plp {

enum PrimitiveType {
	POINTS =  GL_POINTS,
	LINES =  GL_LINES,
	LINE_LOOP =  GL_LINE_LOOP,
	LINE_STRIP =  GL_LINE_STRIP,
	TRIANGLES =  GL_TRIANGLES,
	TRIANGLE_STRIP =  GL_TRIANGLE_STRIP,
	TRIANGLE_FAN =  GL_TRIANGLE_FAN,
	LINES_ADJACENCY =  GL_LINES_ADJACENCY,
	LINE_STRIP_ADJACENCY =  GL_LINE_STRIP_ADJACENCY,
	TRIANGLES_ADJACENCY =  GL_TRIANGLES_ADJACENCY,
	TRIANGLE_STRIP_ADJACENCY =  GL_TRIANGLE_STRIP_ADJACENCY,
	PATCHES = GL_PATCHES
};

class RawModel
{

public:

	RawModel(std::size_t nbVerticesToDraw, PrimitiveType type = TRIANGLES, std::size_t patchSize = 0);

	RawModel(RawModel&) = delete;
	RawModel& operator=(RawModel&) = delete;

	RawModel(RawModel&&) noexcept;
	RawModel& operator=(RawModel&&) noexcept;

	~RawModel();

	void addBuffer(StaticBufferStorage<>&& buffer, Attribute const& attrib, unsigned int attribDivisor = 0);

	void addBuffer(SharedBuffer<> const& buffer, Attribute const& attrib, unsigned int attribDivisor = 0);

	void addBuffer(StaticBufferStorage<>&& buffer, std::vector<Attribute> const& attribs, unsigned int attribDivisor = 0);

	void addBuffer(SharedBuffer<> const& buffer, std::vector<Attribute> const& attribs, unsigned int attribDivisor = 0);

	bool setElementBuffer(StaticBufferStorage<ELEMENT_ARRAY_BUFFER>&& buffer);

	bool setElementBuffer(SharedBuffer<ELEMENT_ARRAY_BUFFER> buffer);

	void setNbVerticesToDraw(std::size_t);

	std::size_t getNbVerticesToDraw() const;

	PrimitiveType getType() const;

	GLuint getID() const;

	void draw(std::size_t instanceCount = 1) const;

	void draw(TransformFeedbackObject const& tf) const;

	std::optional<std::pair<unsigned int, Attribute>> getAttribute(unsigned int index) const;

	void printAttributes() const;

	/**
	 * @brief Returns the maximum value for a vertex atribute's index
	 * The returned value will typically be 16
	 * @return Value of GL_MAX_VERTEX_ATTRIBS
	 */
	static GLuint getMaxVertexAttribs();

	static GLuint getMaxVertexAttribBindings();

	static GLuint getMaxVertexAttribStride();

	static GLuint getMaxVertexAttribRelativeOffset();

private:

	void addBuffer(GLuint vbo, GLuint bindingPoint, GLsizei stride, unsigned int attribDivisor = 0);

	void addAttribute(GLuint vboIndex, Attribute const& attrib, GLuint relativeOffset = 0);
	
	GLuint id{};

	std::size_t nbVerticesToDraw;
	PrimitiveType type;
	std::size_t patchSize;

	bool hasElementBuffer = false;
	bool isPatches = false;

	std::vector<Attribute> attributes;
	std::vector<SharedBuffer<>> boundBuffers;
	SharedBuffer<ELEMENT_ARRAY_BUFFER> elements;
};

using SharedRawModel = std::shared_ptr<RawModel>;

}


#endif