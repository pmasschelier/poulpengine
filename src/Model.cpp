#include "Model.hpp"

namespace plp {

Model::Model(std::shared_ptr<RawModel> model,
			std::shared_ptr<ShaderProgram> shader) :
	model(model), shader(shader)

{
	texturesId.fill(0);
}



Model::Model(std::shared_ptr<RawModel> model,
			std::shared_ptr<ProgramPipeline> pipeline) :
	model(model), pipeline(pipeline)
{
	texturesId.fill(0);
}

constexpr GLbitfield 
	mapping_flags = GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT,
	storage_flags = GL_DYNAMIC_STORAGE_BIT | mapping_flags;

void Model::setMaterial(Material const& material)
{
	if(!m_materialUBO) {
		glCreateBuffers(1, &m_materialUBO);
		glNamedBufferStorage(m_materialUBO, sizeof(Material), &material, storage_flags);
	}

	this->material = material;
	glNamedBufferSubData(m_materialUBO, 0, sizeof(Material), &material);
}

void Model::addTexture(std::shared_ptr<Texture2D> const& texture, std::size_t unit)
{
	if(unit > 15)
		throw std::runtime_error("Texture unit should be a number between 0 and 15 (included).");
	textures[unit] = texture;
	texturesId[unit] = texture->getNativeHandle();
}

void Model::render() const {
	// shader->setUniform("model", transform);
	if(shader)
		ShaderProgram::bind(shader->getID());
	if(pipeline)
		ProgramPipeline::bind(pipeline->getId());


	[[unlikely]] if(!cullFace)
		glDisable(GL_CULL_FACE);

	glBindTextures(0, texturesId.size(), texturesId.data());
	
	glBindVertexArray(model->getVAO());

	if(m_materialUBO) {
		glBindBufferBase(GL_UNIFORM_BUFFER, ShaderProgram::MATERIAL, m_materialUBO);
	}

	if(model->isPatches()) {
		glPatchParameteri(GL_PATCH_VERTICES, model->getPatchSize());
		glDrawArrays(GL_PATCHES, 0, model->getSize());
	}
	else if(model->hasElements())
		glDrawElements(GL_TRIANGLES, model->getSize(), GL_UNSIGNED_INT, nullptr);
	else
		glDrawArrays(GL_TRIANGLES, 0, model->getSize());

	
	if(m_materialUBO) {
		glBindBufferBase(GL_UNIFORM_BUFFER, ShaderProgram::MATERIAL, 0);
	}
	
	glBindVertexArray(0);


	[[unlikely]] if(!cullFace)
		glEnable(GL_CULL_FACE);
	
	if(shader)
		ShaderProgram::bind(0);
	if(pipeline)
		ProgramPipeline::bind(0);
}

void Model::setCullFace(bool activate)
{
	this->cullFace = activate;
}

bool Model::getCullFace() const
{
	return cullFace;
}

}