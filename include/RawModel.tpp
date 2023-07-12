namespace plp {

template<std::size_t N>
bool RawModel::addFloatVertexAttribute(std::span<float, N> const& attributes, AttributeLayout layout, GLint size)
{
	StaticBufferStorage storage(attributes);
	if(!storage.getVBO()) return false;

	assert(N % size == 0);

	bool ret = addFloatVertexAttribute(storage.getVBO(), N / size, layout, size);
	if(!ret) return false;

	return glGetError() == GL_NO_ERROR;
}

}