#include "Renderable.hpp"

#include <cstring>
#include <utility>

namespace plp
{

// static void writeQueryResult(std::pair<GLenum, GLuint> query, Renderable::QueryData* data) {
// 	std::uint32_t value;
// 	glGetQueryObjectuiv(query.second, GL_QUERY_RESULT, &value);
// 	if(query.first == GL_PRIMITIVES_GENERATED) data->primitives_generated = value;
// 	if(query.first == GL_TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN)
// data->transform_feedback_primitives_written = value; 	if(query.first ==
// GL_TRANSFORM_FEEDBACK_OVERFLOW) data->transform_feedback_overflow = value; 	if(query.first ==
// GL_TRANSFORM_FEEDBACK_STREAM_OVERFLOW) data->transform_feedback_stream_overflow = value;
// 	if(query.first == GL_SAMPLES_PASSED) data->samples_passed = value;
// 	if(query.first == GL_ANY_SAMPLES_PASSED) data->any_samples_passed = value;
// 	if(query.first == GL_ANY_SAMPLES_PASSED_CONSERVATIVE) data->any_samples_passed_conservative =
// value; 	if(query.first == GL_TIME_ELAPSED) data->time_elapsed = value; 	if(query.first ==
// GL_VERTICES_SUBMITTED) data->vertices_submitted = value; 	if(query.first ==
// GL_PRIMITIVES_SUBMITTED) data->primitives_submitted = value; 	if(query.first ==
// GL_VERTEX_SHADER_INVOCATIONS) data->vertex_shader_invocations = value; 	if(query.first ==
// GL_TESS_CONTROL_SHADER_PATCHES) data->tess_control_shader_patches = value; 	if(query.first ==
// GL_TESS_EVALUATION_SHADER_INVOCATIONS) data->tess_evaluation_shader_invocations = value;
// 	if(query.first == GL_GEOMETRY_SHADER_INVOCATIONS) data->geometry_shader_invocations = value;
// 	if(query.first == GL_GEOMETRY_SHADER_PRIMITIVES_EMITTED)
// data->geometry_shader_primitives_emitted = value; 	if(query.first ==
// GL_CLIPPING_INPUT_PRIMITIVES) data->clipping_input_primitives = value; 	if(query.first ==
// GL_CLIPPING_OUTPUT_PRIMITIVES) data->clipping_output_primitives = value; 	if(query.first ==
// GL_FRAGMENT_SHADER_INVOCATIONS) data->fragment_shader_invocations = value; 	if(query.first ==
// GL_COMPUTE_SHADER_INVOCATIONS) data->compute_shader_invocations = value;
// }

void Renderable::setBaseInstance(unsigned int baseInstance)
{
	this->baseInstance = baseInstance;
}

void Renderable::setInstanceCount(unsigned int instanceCount)
{
	this->instanceCount = instanceCount;
}

unsigned int Renderable::getInstanceCount() const {
	return instanceCount;
}

const RawModel& Renderable::getRawModel() const
{
	return *rawmodel;
}

Renderable::Renderable(RawModel &&rawmodel, std::shared_ptr<AbstractShaderProgram> program) : Renderable(std::make_shared<RawModel>(std::forward<RawModel>(rawmodel)), std::move(program))
{
}

Renderable::Renderable(
	std::shared_ptr<const RawModel> rawmodel, std::shared_ptr<AbstractShaderProgram> program
)
	: program(std::move(program)),
	  rawmodel(std::move(rawmodel))
{
}

void Renderable::render() const
{
	program->bind([this]() { rawmodel->draw(instanceCount, baseInstance); });
}

void Renderable::render(StaticBufferStorage &command) const
{
	program->bind([this, &command]() { rawmodel->draw(command); });
}

DrawIndirectCommand Renderable::createIndirectRenderingCommand() const
{
	DrawIndirectCommand command;
	if (rawmodel->hasElementBuffer())
	{
		command = DrawElementsIndirectCommand{
			rawmodel->getNbVerticesToDraw(), instanceCount, rawmodel->getFirstVertex(), 0,
			baseInstance
		};
		return command;
	}
	command = DrawArraysIndirectCommand{
		rawmodel->getNbVerticesToDraw(), instanceCount, rawmodel->getFirstVertex(), baseInstance
	};
	return command;
}

} // namespace plp
