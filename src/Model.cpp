#include "Model.hpp"

namespace plp {

Model::Model(std::shared_ptr<RawModel> model, std::shared_ptr<ShaderProgram> shader) :
	shader(shader), model(model)

{

}

void Model::render() const {
	// shader->setUniform("model", transform);
	ShaderProgram::bind(shader->getID());
	
	glBindVertexArray(model->getVAO());
	if(!model->hasElements())
		glDrawArrays(GL_TRIANGLES, 0, model->getSize());
	else
		glDrawElements(GL_TRIANGLES, model->getSize(), GL_UNSIGNED_INT, nullptr);
	glBindVertexArray(0);

	ShaderProgram::bind(0);
}

}