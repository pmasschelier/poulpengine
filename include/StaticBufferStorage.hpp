#ifndef STATIC_BUFFER_STORAGE_HPP
#define STATIC_BUFFER_STORAGE_HPP

#include <GL/glew.h>

#include <functional>
#include <memory>
#include <optional>
#include <span>
#include <stdexcept>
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


// -------------- STORAGE SPECIFIC FLAGS --------------
constexpr std::uint16_t DYNAMIC_STORAGE_BIT = GL_DYNAMIC_STORAGE_BIT;
constexpr std::uint16_t CLIENT_STORAGE_BIT = GL_CLIENT_STORAGE_BIT;

// -------------- MAPPING SPECIFIC FLAGS --------------
constexpr std::uint16_t MAP_INVALIDATE_RANGE_BIT = GL_MAP_INVALIDATE_RANGE_BIT;
constexpr std::uint16_t MAP_INVALIDATE_BUFFER_BIT = GL_MAP_INVALIDATE_BUFFER_BIT;
constexpr std::uint16_t MAP_FLUSH_EXPLICIT_BIT = GL_MAP_FLUSH_EXPLICIT_BIT;
constexpr std::uint16_t MAP_UNSYNCHRONIZED_BIT = GL_MAP_UNSYNCHRONIZED_BIT;

// -------------- COMMON FLAGS --------------
constexpr std::uint16_t MAP_READ_BIT = GL_MAP_READ_BIT;
constexpr std::uint16_t MAP_WRITE_BIT = GL_MAP_WRITE_BIT;
constexpr std::uint16_t MAP_PERSISTENT_BIT = GL_MAP_PERSISTENT_BIT;
constexpr std::uint16_t MAP_COHERENT_BIT = GL_MAP_COHERENT_BIT;

constexpr std::uint16_t STORAGE_FLAGS_MASK = MAP_READ_BIT | MAP_WRITE_BIT | MAP_PERSISTENT_BIT | MAP_COHERENT_BIT | DYNAMIC_STORAGE_BIT | CLIENT_STORAGE_BIT;
constexpr std::uint16_t MAPPING_FLAGS_MASK = MAP_READ_BIT | MAP_WRITE_BIT | MAP_PERSISTENT_BIT | MAP_COHERENT_BIT | MAP_INVALIDATE_RANGE_BIT | MAP_INVALIDATE_BUFFER_BIT | MAP_FLUSH_EXPLICIT_BIT | MAP_UNSYNCHRONIZED_BIT;
constexpr std::uint16_t BUFFER_WRITE_COHERENT = MAP_WRITE_BIT | MAP_PERSISTENT_BIT | MAP_COHERENT_BIT;
constexpr std::uint16_t BUFFER_READ_COHERENT = MAP_READ_BIT | MAP_PERSISTENT_BIT | MAP_COHERENT_BIT;

template<BufferObjectType K = ARRAY_BUFFER>
class StaticBufferStorage
{

	friend RawModel;

protected:

	StaticBufferStorage() = default;

public:

	static void checkStorageFlags(std::uint16_t flags)
	{
		if((flags & MAP_PERSISTENT_BIT) && !((flags & MAP_READ_BIT) || (flags & MAP_WRITE_BIT)))
			throw std::invalid_argument("Error: MAP_PERSISTENT_BIT should always be used in combination with MAP_READ_BIT or MAP_WRITE_BIT when creating a buffer storage.");
		if((flags & MAP_COHERENT_BIT) && !(flags & MAP_PERSISTENT_BIT))
			throw std::invalid_argument("Error: MAP_COHERENT_BIT should always be used in combination with MAP_PERSISTENT_BIT.");
	}

	static void allowMapping(std::uint16_t flags) {
		if(!(flags & MAP_READ_BIT) && !(flags & MAP_WRITE_BIT))
			throw std::logic_error("Error: Attempt to map a buffer without MAP_READ_BIT or MAP_WRITE_BIT set.");
		if((flags & MAP_READ_BIT) && (flags & MAP_INVALIDATE_RANGE_BIT) && (flags & MAP_INVALIDATE_BUFFER_BIT) && (flags & MAP_UNSYNCHRONIZED_BIT))
			throw std::logic_error("Error: Attempt to map a buffer with MAP_READ_BIT set and one of (MAP_INVALIDATE_RANGE_BIT, MAP_INVALIDATE_BUFFER_BIT, MAP_UNSYNCHRONIZED_BIT) bits set.");
		if((flags & MAP_FLUSH_EXPLICIT_BIT) && !(flags & MAP_WRITE_BIT))
			throw std::logic_error("Error: Attempt to map a buffer with MAP_FLUSH_EXPLICIT_BIT bit set while MAP_WRITE_BIT is not set.");
	}

	template<typename T, std::size_t N>
	StaticBufferStorage(std::span<T, N> const& data, std::uint16_t flags = 0)
	{
		create(data.size_bytes(), data.data(), flags);
	}

	StaticBufferStorage(std::size_t sizeBytes, std::uint16_t flags = 0)
	{
		create(sizeBytes, nullptr, flags);
	}

	template<typename T, std::size_t N>
	StaticBufferStorage(std::size_t sizeBytes, std::span<T, N> const& data, std::uint16_t flags = 0)
	{
		std::vector<std::byte> bytes;
		auto data_bytes = std::as_bytes(data);
		bytes.assign(data_bytes.begin(), data_bytes.end());
		bytes.resize(sizeBytes);
		create(bytes.size(), bytes.data(), flags);
	}

private:

	void create(GLsizeiptr sizeBytes, const void* data, std::uint16_t flags)
	{
#ifndef NDEBUG
		checkStorageFlags(flags);
#endif
		glCreateBuffers(1, &id);
		glNamedBufferStorage(id, sizeBytes, data, flags & STORAGE_FLAGS_MASK);
		this->sizeBytes = sizeBytes;
		this->flags = flags;
	}

public:

	StaticBufferStorage(StaticBufferStorage&) = delete;
	StaticBufferStorage& operator=(StaticBufferStorage&) = delete;

	StaticBufferStorage(StaticBufferStorage&& other) noexcept :
		id(std::exchange(other.id, 0)),
		sizeBytes(std::exchange(other.sizeBytes, 0)),
		flags(std::exchange(other.flags, 0)) {}

	StaticBufferStorage& operator=(StaticBufferStorage&& other) noexcept
	{
		id = std::exchange(other.id, 0);
		sizeBytes = std::exchange(other.sizeBytes, 0);
		flags = std::exchange(other.flags, 0);
		return *this;
	}

	~StaticBufferStorage()
	{
		if(glIsBuffer(id))
			glDeleteBuffers(1, &id);
	}

	void bind(GLuint index) const
	{
		static_assert(
			K == ATOMIC_COUNTER_BUFFER ||
			K == TRANSFORM_FEEDBACK_BUFFER ||
			K == UNIFORM_BUFFER ||
			K == SHADER_STORAGE_BUFFER, 
			"Only ATOMIC_COUNTER_BUFFER, TRANSFORM_FEEDBACK_BUFFER, UNIFORM_BUFFER, SHADER_STORAGE_BUFFER can be bound to indexed targets.");
		glBindBufferBase(K, index, id);
	}

	void bind(GLuint index, std::function<void()> const& action, bool save = false) const
	{
		static_assert(
			K == ATOMIC_COUNTER_BUFFER ||
			K == TRANSFORM_FEEDBACK_BUFFER ||
			K == UNIFORM_BUFFER ||
			K == SHADER_STORAGE_BUFFER, 
			"Only ATOMIC_COUNTER_BUFFER, TRANSFORM_FEEDBACK_BUFFER, UNIFORM_BUFFER, SHADER_STORAGE_BUFFER can be bound to indexed targets.");
		GLint saved{};
		if(save)
			glGetIntegeri_v(K, index, &saved);
		glBindBufferBase(K, index, id);
		action();
		glBindBufferBase(K, index, saved);
	}

	std::byte* map() {
#ifndef NDEBUG
		allowMapping(flags);
#endif
		return reinterpret_cast<std::byte*>(glMapNamedBufferRange(id, 0, sizeBytes, flags & MAPPING_FLAGS_MASK));
	}

	void unmap() {
		if(mapped) glUnmapNamedBuffer(id);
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
	std::uint16_t flags;

private:
	bool mapped = false;

};

template<BufferObjectType T = ARRAY_BUFFER>
using SharedBuffer = std::shared_ptr<const StaticBufferStorage<T>>;

}

#endif