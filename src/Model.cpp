#include "Model.hpp"

namespace plp {

Model::Model(std::shared_ptr<RawModel> model,
			std::shared_ptr<ShaderProgram> shader) :
	shader(shader), model(model)

{
	texturesId.fill(0);
}

void Model::addTexture(std::shared_ptr<Texture2D> const& texture, std::size_t unit)
{
	if(unit < 0 || unit > 15)
		throw std::runtime_error("Texture unit should be a number between 0 and 15 (included).");
	textures[unit] = texture;
	texturesId[unit] = texture->getNativeHandle();
}

void Model::render() const {
	// shader->setUniform("model", transform);
	ShaderProgram::bind(shader->getID());

	glBindTextures(0, texturesId.size(), texturesId.data());
	
	glBindVertexArray(model->getVAO());
	if(!model->hasElements())
		glDrawArrays(GL_TRIANGLES, 0, model->getSize());
	else
		glDrawElements(GL_TRIANGLES, model->getSize(), GL_UNSIGNED_INT, nullptr);
	glBindVertexArray(0);
	
	ShaderProgram::bind(0);
}

}