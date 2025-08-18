#ifndef MAPPEDBUFFERSTORAGE_HPP
#define MAPPEDBUFFERSTORAGE_HPP

#include "StaticBufferStorage.hpp"
#include <iostream>

namespace plp
{

template<typename S = std::byte[], std::uint16_t F = BUFFER_WRITE_COHERENT>
requires coherent_storage_flags<F> && flags_allow_mapping<F>
class MappedBufferStorage : public StaticBufferStorage
{

public:

	explicit MappedBufferStorage(const S *src = nullptr)
		requires(!std::is_array_v<S>)
	{
		std::cout << "CREATE SCALAR MappedBufferStorage of size " << sizeof(S) << std::endl;
		create(sizeof(S), src, F);
	}

	explicit MappedBufferStorage(std::size_t size)
		requires(std::is_array_v<S>)
	{
		std::cout << "CREATE ARRAY MappedBufferStorage of size " << size * sizeof(std::remove_extent_t<S>) << "\t( " << size << " elements)" << std::endl;
		create(size * sizeof(std::remove_extent_t<S>), nullptr, F);
	}

	MappedBufferStorage(MappedBufferStorage &&other) noexcept = default;

	MappedBufferStorage &operator=(MappedBufferStorage &&other) noexcept = default;

	~MappedBufferStorage() override = default;

	class UnMapper {
	
		GLuint id;

	public:

		explicit UnMapper(GLuint id = 0)
			: id(id)
		{
		}

		UnMapper(UnMapper&) = delete;
		UnMapper& operator=(UnMapper&) = delete;

		UnMapper(UnMapper&& other) = default;
		UnMapper& operator=(UnMapper&&) = default;

		void swap(UnMapper &other) noexcept
		{
			std::swap(id, other.id);
		}
	
		void operator()(std::remove_extent_t<S>*) {
			if(glIsBuffer(id))
				glUnmapNamedBuffer(id);
		}
	};

	using ConstMappedPtr = std::unique_ptr<const S, UnMapper>;

	[[nodiscard]] ConstMappedPtr map() const
		requires(!flags_allow_writing<F>)
	{
		return mapBuffer();
	}

	using MappedPtr = std::unique_ptr<S, UnMapper>;

	[[nodiscard]] MappedPtr map()
		requires flags_allow_writing<F>
	{
		return mapBuffer();
	}

protected:

	[[nodiscard]] MappedPtr mapBuffer() const
	{
		void *void_ptr = glMapNamedBufferRange(id, 0, sizeBytes, F & MAPPING_FLAGS_MASK);
		assert(void_ptr);
		MappedPtr ptr(static_cast<std::remove_extent_t<S> *>(void_ptr), UnMapper(id));
		return ptr;
	}

};

} // namespace plp

#endif
