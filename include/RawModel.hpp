#ifndef RAWMODEL_HPP
#define RAWMODEL_HPP

#include "PoulpEngine.hpp"
#include <span>

namespace plp {

class RawModel
{

public:

	class StaticBufferStorage
	{

	public:

		template<typename T, std::size_t N>
		StaticBufferStorage(std::span<T, N> const& data);

		~StaticBufferStorage();

		GLuint getVBO() const { return m_VBO; };

	private:

		GLuint m_VBO;

	};
	

	enum AttributeLayout {
		POSITIONS = 0,
		COLORS,
		UVS,
		NORMALS
	};

public:

	RawModel();
	~RawModel();

	template<typename T, std::size_t N>
	bool addVertexAttribute(std::span<T, N> const& attributes, AttributeLayout layout = POSITIONS, std::size_t attribute_size = 3);

	bool addVertexAttribute(GLuint vbo, AttributeLayout layout = POSITIONS, std::size_t attribute_size = 3);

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
		GLsizei m_nb_vertex;
		GLsizei m_nb_elements;
	};
	
	
};

}

#include "RawModel.tpp"

#endif