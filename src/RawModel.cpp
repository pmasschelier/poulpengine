#include "RawModel.hpp"

namespace plp {

RawModel::RawModel(/* args */) : m_hasElements(false)
{
	glCreateVertexArrays(1, &m_VAO);
}

RawModel::~RawModel()
{
	glDeleteVertexArrays(1, &m_VAO);
}

bool RawModel::addFloatVertexAttribute(GLuint vbo, GLsizei nb_vertex, AttributeLayout layout, GLint size)
{
	if(!m_hasElements) {
		assert(m_nb_vertex == 0 || m_nb_vertex == nb_vertex);
		m_nb_vertex = nb_vertex;
	}
	const GLuint vboIndex = layout, attributeIndex = layout;
	glVertexArrayVertexBuffer(m_VAO, vboIndex, vbo, 0, size * sizeof(float));
	glEnableVertexArrayAttrib(m_VAO, attributeIndex);
	glVertexArrayAttribFormat(m_VAO, attributeIndex, size, GL_FLOAT, GL_FALSE, 0);
	glVertexArrayAttribBinding(m_VAO, attributeIndex, vboIndex);
	return glGetError() == GL_NO_ERROR;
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
}


bool RawModel::hasElements() const
{
	return m_hasElements;
}

GLuint RawModel::getVAO() const
{
	return m_VAO;
}

GLsizei RawModel::getSize() const
{
	return m_hasElements ? m_nb_elements : m_nb_vertex;
}

}