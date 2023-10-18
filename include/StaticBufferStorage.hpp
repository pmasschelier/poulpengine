#ifndef STATIC_BUFFER_STORAGE_HPP
#define STATIC_BUFFER_STORAGE_HPP

#include <GL/glew.h>
#include <optional>
#include <span>
#include <utility>

#include <vector>

namespace plp {

class RawModel;

enum BufferObjectType {
	ARRAY_BUFFER =  GL_ARRAY_BUFFER,
	ELEMENT_ARRAY_BUFFER =  GL_ELEMENT_ARRAY_BUFFER,
	COPY_READ_BUFFER =  GL_COPY_READ_BUFFER,
	COPY_WRITE_BUFFER =  GL_COPY_WRITE_BUFFER,
	PIXEL_UNPACK_BUFFER =  GL_PIXEL_UNPACK_BUFFER,
	PIXEL_PACK_BUFFER =  GL_PIXEL_PACK_BUFFER,
	QUERY_BUFFER =  GL_QUERY_BUFFER,
	TEXTURE_BUFFER =  GL_TEXTURE_BUFFER,
	TRANSFORM_FEEDBACK_BUFFER =  GL_TRANSFORM_FEEDBACK_BUFFER,
	UNIFORM_BUFFER =  GL_UNIFORM_BUFFER,
	DRAW_INDIRECT_BUFFER =  GL_DRAW_INDIRECT_BUFFER,
	ATOMIC_COUNTER_BUFFER =  GL_ATOMIC_COUNTER_BUFFER,
	DISPATCH_INDIRECT_BUFFER =  GL_DISPATCH_INDIRECT_BUFFER,
	SHADER_STORAGE_BUFFER =  GL_SHADER_STORAGE_BUFFER
};

template<BufferObjectType K = ARRAY_BUFFER>
class StaticBufferStorage
{

	friend RawModel;

protected:

	StaticBufferStorage() = default;

public:

	template<typename T, std::size_t N>
	StaticBufferStorage(std::span<T, N> const& data) : sizeBytes(data.size_bytes())
	{
		glCreateBuffers(1, &id);
		glNamedBufferStorage(id, data.size_bytes(), data.data(), 0);
	}

	StaticBufferStorage(std::size_t sizeBytes) : sizeBytes(sizeBytes)
	{
		glCreateBuffers(1, &id);
		glNamedBufferStorage(id, sizeBytes, nullptr, 0);
	}

	template<typename T, std::size_t N>
	StaticBufferStorage(std::span<T, N> const& data, std::size_t sizeBytes) : sizeBytes(sizeBytes)
	{
		glCreateBuffers(1, &id);
		std::vector<std::byte> bytes;
		auto data_bytes = std::as_bytes(data);
		bytes.assign(data_bytes.begin(), data_bytes.end());
		bytes.resize(sizeBytes);
		glNamedBufferStorage(id, bytes.size(), bytes.data(), 0);
	}

	StaticBufferStorage(StaticBufferStorage&) = delete;
	StaticBufferStorage& operator=(StaticBufferStorage&) = delete;

	StaticBufferStorage(StaticBufferStorage&& other) noexcept :
		id(std::exchange(other.id, 0)),
		sizeBytes(std::exchange(other.sizeBytes, 0)) {}

	StaticBufferStorage& operator=(StaticBufferStorage&& other) noexcept
	{
		id = std::exchange(other.id, 0);
		sizeBytes = std::exchange(other.sizeBytes, 0);
		return *this;
	}

	~StaticBufferStorage()
	{
		if(glIsBuffer(id))
			glDeleteBuffers(1, &id);
	}

	GLuint getID() const
	{
		return id;
	}

	std::size_t getSizeBytes() const
	{
		return sizeBytes;
	}

protected:

	GLuint id;
	std::size_t sizeBytes{};

};

}

#endif