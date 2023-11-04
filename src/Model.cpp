#include "Model.hpp"

namespace plp {

Model::Model(RawModel &&model, std::shared_ptr<ShaderProgram> program) :
	Model(std::make_shared<RawModel>(std::forward<RawModel>(model)), program)
{
}

Model::Model(std::shared_ptr<const RawModel> model,
			std::shared_ptr<ShaderProgram> program) :
	model(model), program(program)

{
	texturesId.fill(0);
}

Model::Model(std::shared_ptr<const RawModel> model,
			std::shared_ptr<ProgramPipeline> pipeline) :
	model(model), pipeline(pipeline)
{
	texturesId.fill(0);
}

void Model::setRawModel(std::shared_ptr<RawModel> model)
{
	this->model = model;
}

void Model::setProgram(std::shared_ptr<ShaderProgram> program)
{
	this->program = program;
}

void Model::setPipeline(std::shared_ptr<ProgramPipeline> pipeline)
{
	this->pipeline = pipeline;
}

Model::Model()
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

void Model::setInstanceCount(unsigned int instanceCount)
{
	this->instanceCount = instanceCount;
}

unsigned int Model::getInstanceCount() const {
	return instanceCount;
}

void Model::checkTextureUnit(std::size_t unit) {
	if(unit > MAX_TEXTURE_UNITS)
		throw std::runtime_error("Texture unit should be a number between 0 and 15 (included).");
}

void Model::addTexture(std::shared_ptr<Texture> const& texture, std::string const& samplerName, std::size_t unit)
{
#ifndef NDEBUG
	checkTextureUnit(unit);
#endif
	textures[unit] = std::make_optional(std::make_pair(samplerName, texture));
	texturesId[unit] = texture->getNativeHandle();
}

static constexpr GLenum queryBitToTarget(int bit) {
	if(bit == Model::PRIMITIVES_GENERATED) return GL_PRIMITIVES_GENERATED;
	if(bit == Model::TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN) return GL_TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN;
	if(bit == Model::TRANSFORM_FEEDBACK_OVERFLOW) return GL_TRANSFORM_FEEDBACK_OVERFLOW;
	if(bit == Model::TRANSFORM_FEEDBACK_STREAM_OVERFLOW) return GL_TRANSFORM_FEEDBACK_STREAM_OVERFLOW;
	if(bit == Model::SAMPLES_PASSED) return GL_SAMPLES_PASSED;
	if(bit == Model::ANY_SAMPLES_PASSED) return GL_ANY_SAMPLES_PASSED;
	if(bit == Model::ANY_SAMPLES_PASSED_CONSERVATIVE) return GL_ANY_SAMPLES_PASSED_CONSERVATIVE;
	if(bit == Model::TIME_ELAPSED) return GL_TIME_ELAPSED;
	if(bit == Model::VERTICES_SUBMITTED) return GL_VERTICES_SUBMITTED;
	if(bit == Model::PRIMITIVES_SUBMITTED) return GL_PRIMITIVES_SUBMITTED;
	if(bit == Model::VERTEX_SHADER_INVOCATIONS) return GL_VERTEX_SHADER_INVOCATIONS;
	if(bit == Model::TESS_CONTROL_SHADER_PATCHES) return GL_TESS_CONTROL_SHADER_PATCHES;
	if(bit == Model::TESS_EVALUATION_SHADER_INVOCATIONS) return GL_TESS_EVALUATION_SHADER_INVOCATIONS;
	if(bit == Model::GEOMETRY_SHADER_INVOCATIONS) return GL_GEOMETRY_SHADER_INVOCATIONS;
	if(bit == Model::GEOMETRY_SHADER_PRIMITIVES_EMITTED) return GL_GEOMETRY_SHADER_PRIMITIVES_EMITTED;
	if(bit == Model::CLIPPING_INPUT_PRIMITIVES) return GL_CLIPPING_INPUT_PRIMITIVES;
	if(bit == Model::CLIPPING_OUTPUT_PRIMITIVES) return GL_CLIPPING_OUTPUT_PRIMITIVES;
	if(bit == Model::FRAGMENT_SHADER_INVOCATIONS) return GL_FRAGMENT_SHADER_INVOCATIONS;
	if(bit == Model::COMPUTE_SHADER_INVOCATIONS) return GL_COMPUTE_SHADER_INVOCATIONS;
	return 0;
}

static void writeQueryResult(std::pair<GLenum, GLuint> query, Model::QueryData* data) {
	std::uint32_t value;
	glGetQueryObjectuiv(query.second, GL_QUERY_RESULT, &value);
	if(query.first == GL_PRIMITIVES_GENERATED) data->primitives_generated = value;
	if(query.first == GL_TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN) data->transform_feedback_primitives_written = value;
	if(query.first == GL_TRANSFORM_FEEDBACK_OVERFLOW) data->transform_feedback_overflow = value;
	if(query.first == GL_TRANSFORM_FEEDBACK_STREAM_OVERFLOW) data->transform_feedback_stream_overflow = value;
	if(query.first == GL_SAMPLES_PASSED) data->samples_passed = value;
	if(query.first == GL_ANY_SAMPLES_PASSED) data->any_samples_passed = value;
	if(query.first == GL_ANY_SAMPLES_PASSED_CONSERVATIVE) data->any_samples_passed_conservative = value;
	if(query.first == GL_TIME_ELAPSED) data->time_elapsed = value;
	if(query.first == GL_VERTICES_SUBMITTED) data->vertices_submitted = value;
	if(query.first == GL_PRIMITIVES_SUBMITTED) data->primitives_submitted = value;
	if(query.first == GL_VERTEX_SHADER_INVOCATIONS) data->vertex_shader_invocations = value;
	if(query.first == GL_TESS_CONTROL_SHADER_PATCHES) data->tess_control_shader_patches = value;
	if(query.first == GL_TESS_EVALUATION_SHADER_INVOCATIONS) data->tess_evaluation_shader_invocations = value;
	if(query.first == GL_GEOMETRY_SHADER_INVOCATIONS) data->geometry_shader_invocations = value;
	if(query.first == GL_GEOMETRY_SHADER_PRIMITIVES_EMITTED) data->geometry_shader_primitives_emitted = value;
	if(query.first == GL_CLIPPING_INPUT_PRIMITIVES) data->clipping_input_primitives = value;
	if(query.first == GL_CLIPPING_OUTPUT_PRIMITIVES) data->clipping_output_primitives = value;
	if(query.first == GL_FRAGMENT_SHADER_INVOCATIONS) data->fragment_shader_invocations = value;
	if(query.first == GL_COMPUTE_SHADER_INVOCATIONS) data->compute_shader_invocations = value;
}

void Model::render(glm::mat4 modelMatrix, glm::mat3 inversedTransposedModelMatrix, const std::uint32_t queries, QueryData* data) const {

	std::vector<std::pair<GLenum, GLuint>> queryObjects;

	[[unlikely]]
	if(queries != 0) {
		for(int i = 0; i < 18; i++) {
			int bit = 1 << i;
			if(queries & bit) {
				GLenum target = queryBitToTarget(bit);
				GLuint id;
				glGenQueries(1, &id);
				glBeginQuery(target, id);
				queryObjects.push_back(std::make_pair(target, id));
			}
		}
	}
	
	Bindable* shader = nullptr;

	if(pipeline) {
		pipeline->setUniform(GL_ALL_SHADER_BITS, "model", modelMatrix);
		pipeline->setUniform(GL_ALL_SHADER_BITS, "inversedTransposedModel", inversedTransposedModelMatrix);
		for(unsigned i = 0; i < MAX_TEXTURE_UNITS; i++) {
			if(textures[i])
				pipeline->setUniform(GL_ALL_SHADER_BITS, textures[i].value().first, texturesId[i]);
		}
		shader = pipeline.get();
	}
	else if(program) {
		program->setUniform("model", modelMatrix);
		program->setUniform("inversedTransposedModel", inversedTransposedModelMatrix);
		for(unsigned i = 0; i < MAX_TEXTURE_UNITS; i++) {
			if(textures[i])
				program->setUniform(textures[i].value().first, (int)i);
		}
		shader = program.get();
	}


	[[unlikely]] if(!cullFace)
		glDisable(GL_CULL_FACE);

	glBindTextures(0, texturesId.size(), texturesId.data());
	

	if(m_materialUBO) {
		glBindBufferBase(GL_UNIFORM_BUFFER, ShaderProgram::MATERIAL, m_materialUBO);
	}

	shader->bind([this]() { model->draw(instanceCount); });
	
	if(m_materialUBO) {
		glBindBufferBase(GL_UNIFORM_BUFFER, ShaderProgram::MATERIAL, 0);
	}


	[[unlikely]] if(!cullFace)
		glEnable(GL_CULL_FACE);
	
	for(auto& obj: queryObjects) {
		glEndQuery(obj.first);
		writeQueryResult(obj, data);
	}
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