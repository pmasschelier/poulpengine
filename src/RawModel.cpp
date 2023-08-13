#include "RawModel.hpp"

#include <utility>

namespace plp {

RawModel::RawModel()
{
	glCreateVertexArrays(1, &m_VAO);
}

RawModel::RawModel(RawModel&& right) noexcept :
	m_VAO(std::exchange(right.m_VAO, 0)),
	m_patchSize(std::exchange(right.m_patchSize, 0)),
	m_nb_vertices(std::exchange(right.m_nb_vertices, 0)),
	m_hasElements(std::exchange(right.m_hasElements, false)),
	m_isPatches(std::exchange(right.m_isPatches, false))
{

}

////////////////////////////////////////////////////////////
RawModel& RawModel::operator=(RawModel&& right) noexcept
{
	// Catch self-moving.
	if (&right == this)
	{
		return *this;
	}

	// Destroy the OpenGL texture
	if (m_VAO)
	{
		const GLuint VAO = m_VAO;
		glDeleteVertexArrays(1, &VAO);
	}

	// Move old to new.
	m_VAO 			= std::exchange(right.m_VAO, 0);
	m_hasElements 	= std::exchange(right.m_hasElements, false);
	m_isPatches 	= std::exchange(right.m_isPatches, false);
	m_patchSize 	= std::exchange(right.m_patchSize, 0);
	m_nb_vertices 	= std::exchange(right.m_nb_vertices, 0);
	return *this;
}

RawModel::~RawModel()
{
	glDeleteVertexArrays(1, &m_VAO);
}

bool RawModel::addFloatVertexAttribute(std::span<float> const& attributes, AttributeLayout layout, GLuint size)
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
	glVertexArrayVertexBuffer(m_VAO, vboIndex, vbo, 0, size * sizeof(float));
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
	glVertexArrayVertexBuffer(m_VAO, vboIndex, it->second.getVBO(), 0, size * sizeof(float));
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
}


bool RawModel::hasElements() const
{
	return m_hasElements;
}

bool RawModel::isPatches() const
{
	return m_isPatches;
}

GLint RawModel::getPatchSize() const
{
	return m_patchSize;
}

GLuint RawModel::getVAO() const
{
	return m_VAO;
}

GLsizei RawModel::getSize() const
{
	return m_hasElements ? m_nb_elements : m_nb_vertices;
}

void RawModel::draw() const
{
	glBindVertexArray(getVAO());

	if(isPatches()) {
		glPatchParameteri(GL_PATCH_VERTICES, getPatchSize());
		glDrawArrays(GL_PATCHES, 0, getSize());
	}
	else if(hasElements())
		glDrawElements(GL_TRIANGLES, getSize(), GL_UNSIGNED_INT, nullptr);
	else
		glDrawArrays(GL_TRIANGLES, 0, getSize());

	glBindVertexArray(0);
}

GLuint RawModel::getMaxVertexAttribute()
{
	static GLint value = -1;
	glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &value);
	return static_cast<GLuint>(value);
}

}