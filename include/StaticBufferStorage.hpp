#ifndef STATIC_BUFFER_STORAGE_HPP
#define STATIC_BUFFER_STORAGE_HPP

#include "PoulpEngine.hpp"
#include <span>

namespace plp {

class StaticBufferStorage
{

public:

	template<typename T, std::size_t N>
	StaticBufferStorage(std::span<T, N> const& data)
	{
		glCreateBuffers(1, &m_VBO);
		glNamedBufferStorage(m_VBO, data.size_bytes(), data.data(), 0);
	}

	~StaticBufferStorage()
	{
		glDeleteBuffers(1, &m_VBO);
	}

	GLuint getVBO() const 
	{
		return m_VBO;
	};

private:

	GLuint m_VBO;

};

}

#endif