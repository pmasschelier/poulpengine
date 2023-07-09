namespace plp {

template<typename T, std::size_t N>
RawModel::StaticBufferStorage::StaticBufferStorage(std::span<T, N> const& data)
{
	glCreateBuffers(1, &m_VBO);
	// Unlike glNamedBufferData, glNamedBufferStorage allow to do persistent mapping
	// see: https://stackoverflow.com/a/27840550
	glNamedBufferStorage(m_VBO, data.size_bytes(), data.data(), 0);
}

template<typename T, std::size_t N>
bool RawModel::addVertexAttribute(std::span<T, N> const& attributes, AttributeLayout layout, std::size_t attribute_size)
{
	StaticBufferStorage storage(attributes);
	if(!storage.getVBO()) return false;

	bool ret = addVertexAttribute(storage.getVBO(), layout, attribute_size);
	if(!ret) return false;

	/* « When a buffer [...] is deleted, its name immediately becomes
	 * invalid (e.g. is marked unused), but the underlying object will
	 * not be deleted until it is no longer in use. A buffer [...] object
	 * is in use if any of the following conditions are satisfied:
	 *	• the object is attached to any container object
	 *	• the object is bound to a context bind point in any context
	 *	• any other object contains a view of the data store of the object. »
	 *
	 * - https://registry.khronos.org/OpenGL/specs/gl/glspec46.core.pdf#chapter.5
	 */
	return glGetError() == GL_NO_ERROR;
}

}