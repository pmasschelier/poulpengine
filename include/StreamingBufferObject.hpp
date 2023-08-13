#ifndef STREAMING_BUFFER_OBJECT_HPP
#define STREAMING_BUFFER_OBJECT_HPP

#include "PoulpEngine.hpp"
#include <ranges>

namespace plp
{
	
class StreamingBufferObject
{

public:
	
	StreamingBufferObject()
	{
		glCreateBuffers(1, &m_VBO);
	}

	~StreamingBufferObject()
	{
		glDeleteBuffers(1, &m_VBO);
	}

	template<typename T, std::size_t N>
	void update(std::span<T, N> const& data)
	{
		glNamedBufferData(m_VBO, data.size_bytes(), nullptr, GL_STREAM_DRAW);
		glNamedBufferSubData(m_VBO, 0, data.size_bytes(), data.data());
	}
	
	GLuint getVBO() const 
	{
		return m_VBO;
	};

private:

	GLuint m_VBO;

};

} // namespace plp




#endif