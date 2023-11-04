#ifndef MODEL_HPP
#define MODEL_HPP

#include "RawModel.hpp"
#include "Renderable.hpp"
#include "Shaders/ProgramPipeline.hpp"
#include "Textures/Texture2D.hpp"

#include <array>

namespace plp {

class Model : public Renderable {

public:

	using Renderable::render;

	static constexpr std::size_t MAX_TEXTURE_UNITS = 16;

	struct Material {
		glm::vec4 ambient;
		glm::vec4 diffuse;
		glm::vec3 specular;
		float shininess;
	};

	Model  (RawModel&& model,
			std::shared_ptr<ShaderProgram> program);

	Model  (std::shared_ptr<const RawModel> model,
			std::shared_ptr<ShaderProgram> program);

	Model  (std::shared_ptr<const RawModel> model,
			std::shared_ptr<ProgramPipeline> pipeline);
	
	Model(Model&&) = default;
	Model& operator=(Model&&) = default;

	void setRawModel(std::shared_ptr<RawModel> model);

	void setProgram(std::shared_ptr<ShaderProgram> program);

	void setPipeline(std::shared_ptr<ProgramPipeline> pipeline);

	void setMaterial(Material const& material);

	void setInstanceCount(unsigned int instanceCount);

	unsigned int getInstanceCount() const;

	void addTexture(std::shared_ptr<Texture> const& texture, std::string const& samplerName = "tex", std::size_t unit = 0);

	virtual void render(glm::mat4 modelMatrix, glm::mat3 inversedTransposedModelMatrix, const std::uint32_t queries, QueryData* data) const override;

	void setCullFace(bool activate = true);

	bool getCullFace() const;

protected:

	static void checkTextureUnit(std::size_t unit);

	Model();

	Material material;
	GLuint m_materialUBO{};

	std::shared_ptr<const RawModel> model;

	std::shared_ptr<ShaderProgram> program;
	std::shared_ptr<ProgramPipeline> pipeline;

	std::array<std::optional<std::pair<std::string, std::shared_ptr<Texture>>>, MAX_TEXTURE_UNITS> textures;
	std::array<GLuint, 16> texturesId;

	unsigned int instanceCount = 1;
	bool cullFace = true;
};

}

#endif