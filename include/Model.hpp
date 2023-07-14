#ifndef MODEL_HPP
#define MODEL_HPP

#include "RawModel.hpp"
#include "SceneNode.hpp"
#include "ShaderProgram.hpp"
#include "Texture2D.hpp"

#include <array>

namespace plp {

class Model : public SceneNode {

public:

	struct Material {
		glm::vec4 ambient;
		glm::vec4 diffuse;
		glm::vec4 specular;
		float shininess;
	};

	Model  (std::shared_ptr<RawModel> model,
			std::shared_ptr<ShaderProgram> shader);

	Model  (std::shared_ptr<RawModel> model,
			std::shared_ptr<ShaderProgram> shader,
			Material const& material);

	void setMaterial(Material const& material);
	
	void addTexture(std::shared_ptr<Texture2D> const& texture, std::size_t unit = 0);

	virtual void render() const;

	void setCullFace(bool activate = true);

	bool getCullFace() const;

protected:

	Material material;
	GLuint m_materialUBO{};

	std::shared_ptr<RawModel> model;
	std::shared_ptr<ShaderProgram> shader;

	std::array<std::shared_ptr<Texture2D>, 16> textures;
	std::array<GLuint, 16> texturesId;

	bool cullFace = true;
};

}

#endif