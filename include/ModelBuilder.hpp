#ifndef RAWMODELBUILDER_HPP
#define RAWMODELBUILDER_HPP

#include "InstancedModel.hpp"

namespace plp
{

class ModelBuilder
{

public:

	enum TextureFunction
	{
		TEXTURE_DIFFUSE,
		TEXTURE_SPECULAR,
		TEXTURE_AMBIENT,
		TEXTURE_EMISSIVE,
		TEXTURE_HEIGHT,
		TEXTURE_NORMAL,
		TEXTURE_SHININESS,
		TEXTURE_OPACITY,
		TEXTURE_DISPLACEMENT,
		TEXTURE_LIGHTMAP,
		TEXTURE_REFLECTION,
		TEXTURE_MAX_FUNCTION
	};

	explicit ModelBuilder(
		std::size_t nbVerticesToDraw, PrimitiveType type = TRIANGLES, std::size_t patchSize = 0
	);

	// bool addBuffer(StaticBufferStorage&& buffer, Attribute const& attrib, std::size_t offset = 0,
	// unsigned int attribDivisor = 0);
	//
	// bool addBuffer(SharedBuffer const& buffer, Attribute const& attrib, std::size_t offset = 0,
	// unsigned int attribDivisor = 0);

	bool addBuffer(
		StaticBufferStorage &&buffer, std::vector<Attribute> attribs, std::size_t offset = 0,
		unsigned int attribDivisor = 0
	);

	bool addBuffer(
		SharedBuffer buffer, std::vector<Attribute> attribs, std::size_t offset = 0,
		unsigned int attribDivisor = 0
	);

	void setElementBuffer(StaticBufferStorage&& buffer);

	void setElementBuffer(SharedBuffer buffer);

	void setBoundingBox(glm::vec3 center, glm::vec3 extent);

	void setName(std::string const& name);

	std::string getName() const;

	void setMaterial(Model::Material material);

	bool addTexture(std::shared_ptr<Texture> texture, TextureFunction role = TEXTURE_DIFFUSE);

	std::optional<RawModel> createRaw() const;

	std::optional<Model> create(std::shared_ptr<ShaderProgram> const& program, std::uint32_t instanceCount = 1) const;

	std::optional<Model> create(std::uint32_t instanceCount = 1) const;

	// std::optional<InstancedModel> create(std::shared_ptr<ShaderProgram> const& program, unsigned
	// int instanceCount, unsigned swapBufferCount = 0, bool enableFrustumCulling = true);

	static std::optional<RawModel> create(
		std::size_t nbVerticesToDraw,
		RawModel::BindingPoint bindingPoints,
		SharedBuffer elements = nullptr,
		PrimitiveType type = TRIANGLES,
		std::size_t patchSize = 0
	);

	static std::optional<Model> create(
		std::shared_ptr<ShaderProgram> program,
		std::size_t nbVerticesToDraw,
		RawModel::BindingPoint bindingPoints,
		SharedBuffer elements = nullptr,
		PrimitiveType type = TRIANGLES,
		std::size_t patchSize = 0
	);

	void clear();

private:

	[[nodiscard]] bool checkAttribute(Attribute const &attr, unsigned int relativeOffset = 0) const;

	[[nodiscard]] bool checkBuffer(SharedBuffer const& buffer, GLuint bindingIndex, unsigned int stride);
	
	std::size_t nbVerticesToDraw;
	PrimitiveType type;
	std::size_t patchSize;

	std::optional<Model::Material> material;

	std::vector<RawModel::BindingPoint> boundBuffers;
	std::set<unsigned int> usedAttributeIndices;
	SharedBuffer elements;
	std::array<Collection<Texture>, TEXTURE_MAX_FUNCTION> textures;

	std::string name;

	glm::vec3 center{};
	glm::vec3 extent{};
};


} // namespace plp


#endif