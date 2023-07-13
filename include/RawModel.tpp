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


template<std::size_t N>
bool RawModel::addFloatVertexAttribute(std::span<glm::vec3, N> const& attributes, AttributeLayout layout)
{
	std::span<float, N*3> flatspan(&attributes.front().x, attributes.size() * 3);
	return addFloatVertexAttribute(flatspan, layout, 3);
}


template<std::size_t N>
bool RawModel::addPatches(std::span<glm::vec3, N> vertices, GLint patchSize)
{
	m_isPatches = true;
	m_patchSize = patchSize;
	return addFloatVertexAttribute(vertices);
}