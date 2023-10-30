#ifndef RAWMODEL_HPP
#define RAWMODEL_HPP

#include "Attribute.hpp"
#include "StaticBufferStorage.hpp"
#include "StreamingBufferObject.hpp"
#include "TransformFeedbackObject.hpp"

#include <cassert>
#include <iostream>
#include <memory>
#include <vector>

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

	RawModel(RawModel&&) noexcept;

	RawModel& operator=(RawModel&&) noexcept;

	~RawModel();

private:

	void addBuffer(GLuint vbo, GLuint bindingPoint, GLsizei stride);

	void addAttribute(GLuint vboIndex, Attribute const& attrib, GLuint relativeOffset = 0);

public:

	void addBuffer(StaticBufferStorage<> const& buffer, GLuint bindingPoint, Attribute const& attrib);

	void addBuffer(StaticBufferStorage<> const& buffer, GLuint bindingPoint, std::vector<Attribute> const& attribs);

	bool setElementBuffer(StaticBufferStorage<ELEMENT_ARRAY_BUFFER> const& buffer);
	
	/* bool addFloatVertexAttribute(std::span<float> const& attributes, AttributeLayout layout = POSITIONS, GLuint size = 3);

	template<glm::length_t L, std::size_t N>
	bool addFloatVertexAttribute(std::span<glm::vec<L, float>, N> const& attributes, AttributeLayout layout = POSITIONS);

	bool addFloatVertexAttribute(GLuint vbo, GLsizei nb_vertex, AttributeLayout layout = POSITIONS, GLuint size = 3);

	bool addStreamingVertexAttribute(AttributeLayout layout = POSITIONS, GLuint size = 3);

	bool updateStreamingVertexAttribute(std::span<float> const& attributes, AttributeLayout layout = POSITIONS);

	template<glm::length_t L>
	bool updateStreamingVertexAttribute(std::span<glm::vec<L, float>> const& attributes, AttributeLayout layout = POSITIONS);

	template<glm::length_t L, std::size_t N>
	bool addPatches(std::span<glm::vec<L, float>, N> vertices, GLint patchSize);

	bool addElementBuffer(std::span<unsigned int> const& elements);

	bool addElementBuffer(GLuint ebo, GLsizei nb_elements); */

	void setNbVerticesToDraw(std::size_t);

	std::size_t getNbVerticesToDraw() const;

	PrimitiveType getType() const;

	GLuint getID() const;

	void draw() const;

	void draw(TransformFeedbackObject const& tf);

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
	
	GLuint id{};

	std::size_t nbVerticesToDraw;
	PrimitiveType type;
	std::size_t patchSize;

	bool hasElementBuffer = false;
	bool isPatches = false;
};

#include "RawModel.tpp"

template<BufferObjectType T = ARRAY_BUFFER>
using SharedBuffer = std::shared_ptr<StaticBufferStorage<T>>;
using SharedRawModel = std::shared_ptr<RawModel>;

}


#endif