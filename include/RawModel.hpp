#ifndef RAWMODEL_HPP
#define RAWMODEL_HPP

#include "StaticBufferStorage.hpp"

#include <cassert>
#include <memory>

namespace plp {

using SharedBuffer = std::shared_ptr<StaticBufferStorage>;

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

	template<std::size_t N>
	bool addFloatVertexAttribute(std::span<float, N> const& attributes, AttributeLayout layout = POSITIONS, GLint size = 3);

	template<std::size_t N>
	bool addFloatVertexAttribute(std::span<glm::vec3, N> const& attributes, AttributeLayout layout = POSITIONS);

	template<std::size_t N>
	bool addPatches(std::span<glm::vec3, N> vertices, GLint patchSize);

	bool addFloatVertexAttribute(GLuint vbo, GLsizei nb_vertex, AttributeLayout layout = POSITIONS, GLint size = 3);

	bool addElementBuffer(std::span<unsigned int> const& elements);

	bool addElementBuffer(GLuint ebo, GLsizei nb_elements);

	bool hasElements() const;

	bool isPatches() const;

	GLint getPatchSize() const;

	GLuint getVAO() const;

	GLsizei getSize() const;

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
	
	
};

#include "RawModel.tpp"

}


#endif