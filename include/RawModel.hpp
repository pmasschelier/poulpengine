#ifndef RAWMODEL_HPP
#define RAWMODEL_HPP

#include "StaticBufferStorage.hpp"
#include "StreamingBufferObject.hpp"

#include <cassert>
#include <iostream>
#include <memory>
#include <unordered_map>
#include <unordered_set>

namespace plp {


class RawModel
{

public:

	enum AttributeLayout {
		POSITIONS = 0,
		COLORS,
		UVS,
		NORMALS
	};

public:

	RawModel();

	RawModel(RawModel&&) noexcept;

	RawModel& operator=(RawModel&&) noexcept;

	~RawModel();

	bool addFloatVertexAttribute(std::span<float> const& attributes, AttributeLayout layout = POSITIONS, GLuint size = 3);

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

	bool addElementBuffer(GLuint ebo, GLsizei nb_elements);

	bool hasElements() const;

	bool isPatches() const;

	GLint getPatchSize() const;

	GLuint getVAO() const;

	GLsizei getSize() const;

	void draw() const;

	/**
	 * @brief Returns the maximum value for a vertex atribute's index
	 * The returned value will typically be 16
	 * @return Value of GL_MAX_VERTEX_ATTRIBS
	 */
	static GLuint getMaxVertexAttribute();

private:
	
	GLuint m_VAO{};
	GLint m_patchSize{};

	union
	{
		GLsizei m_nb_vertices{};
		GLsizei m_nb_elements;
	};

	bool m_hasElements = false;
	bool m_isPatches = false;

	std::unordered_map<GLuint, StreamingBufferObject> m_streamingAttributes;
	
	
};

#include "RawModel.tpp"

using SharedBuffer = std::shared_ptr<StaticBufferStorage>;
using SharedRawModel = std::shared_ptr<RawModel>;

}


#endif