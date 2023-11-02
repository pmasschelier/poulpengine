#ifndef STATIC_BUFFER_STORAGE_HPP
#define STATIC_BUFFER_STORAGE_HPP

#include <GL/glew.h>

#include <cassert>
#include <functional>
#include <memory>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace plp {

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

template<BufferObjectType K>
constexpr bool is_bindable = K == ATOMIC_COUNTER_BUFFER || K == TRANSFORM_FEEDBACK_BUFFER || K == UNIFORM_BUFFER || K == SHADER_STORAGE_BUFFER;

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

template<std::uint16_t FLAGS>
constexpr bool coherent_storage_flags =
	((FLAGS & (MAP_READ_BIT | MAP_WRITE_BIT) || !(FLAGS & MAP_PERSISTENT_BIT))) && // On the one hand we need R/W flags to have persistence
	(FLAGS & MAP_PERSISTENT_BIT || !(FLAGS & MAP_COHERENT_BIT)); // On the other hand we need persistence to have coherence

template<std::uint16_t FLAGS>
constexpr bool flags_allow_mapping =
	(FLAGS & (MAP_READ_BIT | MAP_WRITE_BIT)) && // MAP_READ_BIT or MAP_WRITE_BIT should be set
	!(FLAGS & MAP_READ_BIT && (FLAGS & MAP_INVALIDATE_RANGE_BIT | MAP_INVALIDATE_BUFFER_BIT | MAP_UNSYNCHRONIZED_BIT)) && // if M
	(FLAGS & MAP_WRITE_BIT || !(FLAGS & MAP_FLUSH_EXPLICIT_BIT));

template<std::uint16_t FLAGS>
constexpr bool flags_allow_writing = FLAGS & MAP_WRITE_BIT;

class RawModel;

template<BufferObjectType K = ARRAY_BUFFER, typename S = std::byte, std::uint16_t F = 0> requires coherent_storage_flags<F>
class StaticBufferStorage
{

	friend RawModel;

protected:

	StaticBufferStorage() = default;

public:

	template<typename T, std::size_t N>
	StaticBufferStorage(std::span<T, N> const& data)
	{
		create(data.size_bytes(), data.data());
	}

	StaticBufferStorage(std::size_t sizeBytes)
	{
		create(sizeBytes, nullptr);
	}

	template<typename T, std::size_t N>
	StaticBufferStorage(std::size_t sizeBytes, std::span<T, N> const& data)
	{
		std::vector<std::byte> bytes;
		auto data_bytes = std::as_bytes(data);
		bytes.assign(data_bytes.begin(), data_bytes.end());
		bytes.resize(sizeBytes);
		create(bytes.size(), bytes.data());
	}

private:

	void create(GLsizeiptr sizeBytes, const void* data)
	{
		glCreateBuffers(1, &id);
		glNamedBufferStorage(id, sizeBytes, data, F & STORAGE_FLAGS_MASK);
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
		glDeleteBuffers(1, &id);
	}

	void bind(GLuint index) const requires is_bindable<K>
	{
		glBindBufferBase(K, index, id);
	}

	void bind(GLuint index, std::function<void()> const& action, bool save = false) const requires is_bindable<K>
	{
		GLint saved{};
		if(save)
			glGetIntegeri_v(K, index, &saved);
		glBindBufferBase(K, index, id);
		action();
		glBindBufferBase(K, index, saved);
	}



	class UnMapper {
	
		GLuint id;

	public:

		UnMapper(GLuint id = 0) : id(id) {}

		UnMapper(UnMapper&) = delete;
		UnMapper& operator=(UnMapper&) = delete;

		UnMapper(UnMapper&& other) = default;
		UnMapper& operator=(UnMapper&&) = default;

		void swap(UnMapper& other)
		{
			std::swap(id, other.id);
		}
	
		void operator()(std::remove_extent_t<S>*) {
			if(glIsBuffer(id))
				glUnmapNamedBuffer(id);
		}
	};

	using ConstMappedPtr = std::unique_ptr<const S, UnMapper>;

	const ConstMappedPtr& map() requires flags_allow_mapping<F> && (!flags_allow_writing<F>) {
		if(!data)
			mapBuffer();
		assert(data);
		return data;
	}

	using MappedPtr = std::unique_ptr<S, UnMapper>;
	
	const MappedPtr& map() requires flags_allow_mapping<F> && flags_allow_writing<F> {
		if(!data)
			mapBuffer();
		assert(data);
		return data;
	}

	/* void unmap() {
		assert((mapped, "Error: Can't unmap a non-mapped buffer."));
		data.reset();
	} */

	GLuint getID() const
	{
		return id;
	}

	std::size_t getSizeBytes() const
	{
		return sizeBytes;
	}

protected:

	void mapBuffer() {
		void* void_ptr = glMapNamedBufferRange(id, 0, sizeBytes, F & MAPPING_FLAGS_MASK);
		assert(void_ptr);
		MappedPtr ptr (
			reinterpret_cast<std::remove_extent_t<S>*>(void_ptr),
			UnMapper(id)
		);
		assert(ptr);
		data.swap(ptr);
		assert(data);
		assert(!ptr);
	}

	GLuint id;
	std::size_t sizeBytes{};
	std::uint16_t flags;

private:

	bool mapped = false;

	MappedPtr data = nullptr;

};

template<BufferObjectType T = ARRAY_BUFFER>
using SharedBuffer = std::shared_ptr<const StaticBufferStorage<T>>;

}

#endif