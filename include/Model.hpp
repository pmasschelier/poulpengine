#ifndef MODEL_HPP
#define MODEL_HPP

#include "RawModel.hpp"
#include "SceneNode.hpp"
#include "ShaderProgram.hpp"
#include "SFML-based/Texture.hpp"

namespace plp {

class Model : public SceneNode {

public:

	Model  (std::shared_ptr<RawModel> model,
			std::shared_ptr<ShaderProgram> shader);
		
	void addTexture(std::shared_ptr<Texture> const& texture, std::size_t unit = 0);

	virtual void render() const;

protected:

	std::shared_ptr<RawModel> model;
	std::shared_ptr<ShaderProgram> shader;

	std::array<std::shared_ptr<Texture>, 16> textures;
	std::array<GLuint, 16> texturesId;
};

}

#endif