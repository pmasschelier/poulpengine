namespace plp {

template<std::size_t N>
bool RawModel::addFloatVertexAttribute(std::span<float, N> const& attributes, AttributeLayout layout, GLint size)
{
	StaticBufferStorage storage(attributes);
	if(!storage.getVBO()) return false;

	bool ret = addFloatVertexAttribute(storage.getVBO(), layout, size);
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