#ifndef MAPPEDBUFFERSTORAGE_HPP
#define MAPPEDBUFFERSTORAGE_HPP

#include "StaticBufferStorage.hpp"

namespace plp
{

template<BufferObjectType K, typename S, std::uint16_t F = BUFFER_WRITE_COHERENT>
requires coherent_storage_flags<F>
class MappedBufferStorage : public StaticBufferStorage<K>
{

public:

	MappedBufferStorage(std::size_t sizeBytes)
	{
		glCreateBuffers(1, &id);
		glNamedBufferStorage(id, sizeBytes, nullptr, F & STORAGE_FLAGS_MASK);
		this->sizeBytes = sizeBytes;
	}

	~MappedBufferStorage() = default;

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

protected:

	void mapBuffer() {
		void* void_ptr = glMapNamedBufferRange(id, 0, sizeBytes, F & MAPPING_FLAGS_MASK);
		MappedPtr ptr (
			reinterpret_cast<std::remove_extent_t<S>*>(void_ptr),
			UnMapper(id)
		);
		data.swap(ptr);
	}

	MappedPtr data = nullptr;

	using StaticBufferStorage<K>::id;
	using StaticBufferStorage<K>::sizeBytes;

};


} // namespace plp


#endif