/* template<glm::length_t L, std::size_t N>
bool RawModel::addFloatVertexAttribute(std::span<glm::vec<L, float>, N> const& attributes, AttributeLayout layout)
{
	std::span<float> flatspan(&attributes.front().x, attributes.size() * 3);
	return addFloatVertexAttribute(flatspan, layout, 3);
}

template<glm::length_t L>
bool RawModel::updateStreamingVertexAttribute(std::span<glm::vec<L, float>> const& attributes, AttributeLayout layout)
{
	std::span<float> flatspan(&attributes.front().x, attributes.size() * L);
	return updateStreamingVertexAttribute(flatspan, layout);
}

template<glm::length_t L, std::size_t N>
bool RawModel::addPatches(std::span<glm::vec<L, float>, N> vertices, GLint patchSize)
{
	m_isPatches = true;
	m_patchSize = patchSize;
	return addFloatVertexAttribute(vertices);
} */