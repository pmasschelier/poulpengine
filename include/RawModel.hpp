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
	~RawModel();

	template<std::size_t N>
	bool addFloatVertexAttribute(std::span<float, N> const& attributes, AttributeLayout layout = POSITIONS, GLint size = 3);

	bool addFloatVertexAttribute(GLuint vbo, GLsizei nb_vertex, AttributeLayout layout = POSITIONS, GLint size = 3);

	bool addElementBuffer(std::span<unsigned int> const& elements);

	bool addElementBuffer(GLuint ebo, GLsizei nb_elements);

	bool hasElements() const;

	GLuint getVAO() const;

	GLsizei getSize() const;

private:
	
	GLuint m_VAO;
	bool m_hasElements;

	union
	{
		GLsizei m_nb_vertex{};
		GLsizei m_nb_elements;
	};
	
	
};

}

#include "RawModel.tpp"

#endif