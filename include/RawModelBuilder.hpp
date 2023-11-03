#ifndef RAWMODELBUILDER_HPP
#define RAWMODELBUILDER_HPP

#include "RawModel.hpp"

namespace plp
{

class RawModelBuilder
{

public:

	RawModelBuilder(std::size_t nbVerticesToDraw, PrimitiveType type = TRIANGLES, std::size_t patchSize = 0);

	bool addBuffer(StaticBufferStorage<>&& buffer, Attribute const& attrib, unsigned int attribDivisor = 0);

	bool addBuffer(SharedBuffer<> const& buffer, Attribute const& attrib, unsigned int attribDivisor = 0);

	bool addBuffer(StaticBufferStorage<>&& buffer, std::vector<Attribute> const& attribs, unsigned int attribDivisor = 0);

	bool addBuffer(SharedBuffer<> const& buffer, std::vector<Attribute> const& attribs, unsigned int attribDivisor = 0);

	void setElementBuffer(StaticBufferStorage<ELEMENT_ARRAY_BUFFER>&& buffer);

	void setElementBuffer(SharedBuffer<ELEMENT_ARRAY_BUFFER> buffer);

	std::optional<RawModel> create();

	static std::optional<RawModel> create(
		std::size_t nbVerticesToDraw,
		RawModel::BindingPoint bindingPoints,
		SharedBuffer<ELEMENT_ARRAY_BUFFER> elements = nullptr,
		PrimitiveType type = TRIANGLES,
		std::size_t patchSize = 0
	);

	void clear();
	
private:

	[[nodiscard]] bool checkAttribute(Attribute const& attr, unsigned int relativeOffset = 0);

	[[nodiscard]] bool checkBuffer(SharedBuffer<> const& buffer, GLuint bindingIndex, unsigned int stride);
	
	std::size_t nbVerticesToDraw;
	PrimitiveType type;
	std::size_t patchSize;

	std::vector<RawModel::BindingPoint> boundBuffers;
	std::set<unsigned int> usedAttributeIndices;
	SharedBuffer<ELEMENT_ARRAY_BUFFER> elements;

};


} // namespace plp


#endif