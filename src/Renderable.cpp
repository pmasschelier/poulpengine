#include "Renderable.hpp"

#include <cstring>
#include <utility>

namespace plp
{

static constexpr std::pair<GLenum, std::size_t> queryBitToTarget(const std::uint8_t bit)
{
	switch (1 << bit)
	{
	case Renderable::PRIMITIVES_GENERATED:
		return {GL_PRIMITIVES_GENERATED, offsetof(Renderable::QueryData, primitives_generated)};
	case Renderable::TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN:
		return {
			GL_TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN,
			offsetof(Renderable::QueryData, transform_feedback_primitives_written)
		};
	case Renderable::TRANSFORM_FEEDBACK_OVERFLOW:
		return {
			GL_TRANSFORM_FEEDBACK_OVERFLOW,
			offsetof(Renderable::QueryData, transform_feedback_overflow)
		};
	case Renderable::TRANSFORM_FEEDBACK_STREAM_OVERFLOW:
		return {
			GL_TRANSFORM_FEEDBACK_STREAM_OVERFLOW,
			offsetof(Renderable::QueryData, transform_feedback_stream_overflow)
		};
	case Renderable::SAMPLES_PASSED:
		return {GL_SAMPLES_PASSED, offsetof(Renderable::QueryData, samples_passed)};
	case Renderable::ANY_SAMPLES_PASSED:
		return {GL_ANY_SAMPLES_PASSED, offsetof(Renderable::QueryData, any_samples_passed)};
	case Renderable::ANY_SAMPLES_PASSED_CONSERVATIVE:
		return {
			GL_ANY_SAMPLES_PASSED_CONSERVATIVE,
			offsetof(Renderable::QueryData, any_samples_passed_conservative)
		};
	case Renderable::TIME_ELAPSED:
		return {GL_TIME_ELAPSED, offsetof(Renderable::QueryData, time_elapsed)};
	case Renderable::VERTICES_SUBMITTED:
		return {GL_VERTICES_SUBMITTED, offsetof(Renderable::QueryData, vertices_submitted)};
	case Renderable::PRIMITIVES_SUBMITTED:
		return {GL_PRIMITIVES_SUBMITTED, offsetof(Renderable::QueryData, primitives_submitted)};
	case Renderable::VERTEX_SHADER_INVOCATIONS:
		return {
			GL_VERTEX_SHADER_INVOCATIONS, offsetof(Renderable::QueryData, vertex_shader_invocations)
		};
	case Renderable::TESS_CONTROL_SHADER_PATCHES:
		return {
			GL_TESS_CONTROL_SHADER_PATCHES,
			offsetof(Renderable::QueryData, tess_control_shader_patches)
		};
	case Renderable::TESS_EVALUATION_SHADER_INVOCATIONS:
		return {
			GL_TESS_EVALUATION_SHADER_INVOCATIONS,
			offsetof(Renderable::QueryData, tess_evaluation_shader_invocations)
		};
	case Renderable::GEOMETRY_SHADER_INVOCATIONS:
		return {
			GL_GEOMETRY_SHADER_INVOCATIONS,
			offsetof(Renderable::QueryData, geometry_shader_invocations)
		};
	case Renderable::GEOMETRY_SHADER_PRIMITIVES_EMITTED:
		return {
			GL_GEOMETRY_SHADER_PRIMITIVES_EMITTED,
			offsetof(Renderable::QueryData, geometry_shader_primitives_emitted)
		};
	case Renderable::CLIPPING_INPUT_PRIMITIVES:
		return {
			GL_CLIPPING_INPUT_PRIMITIVES, offsetof(Renderable::QueryData, clipping_input_primitives)
		};
	case Renderable::CLIPPING_OUTPUT_PRIMITIVES:
		return {
			GL_CLIPPING_OUTPUT_PRIMITIVES,
			offsetof(Renderable::QueryData, clipping_output_primitives)
		};
	case Renderable::FRAGMENT_SHADER_INVOCATIONS:
		return {
			GL_FRAGMENT_SHADER_INVOCATIONS,
			offsetof(Renderable::QueryData, fragment_shader_invocations)
		};
	case Renderable::COMPUTE_SHADER_INVOCATIONS:
		return {
			GL_COMPUTE_SHADER_INVOCATIONS,
			offsetof(Renderable::QueryData, compute_shader_invocations)
		};
	default:
		std::unreachable();
	};
}

static void writeQueryResult(std::pair<GLenum, GLuint> query, Renderable::QueryData* data) {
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

void Renderable::render(std::bitset<QUERY_COUNT> queries, QueryData *data) const
{
	GLuint query_ids[QUERY_COUNT];
	GLenum targets[QUERY_COUNT];
	std::size_t offsets[QUERY_COUNT];
	const uint8_t query_count = queries.count();
	if (query_count > 0)
	{
		assert(query_count <= QUERY_COUNT);
		glGenQueries(static_cast<GLsizei>(query_count), query_ids);
		for (uint8_t bit = 0, index = 0; bit < QUERY_COUNT; bit++)
			if (queries.test(bit))
			{
				auto [target, offset] = queryBitToTarget(bit);
				targets[index] = target;
				offsets[index] = offset;
				glBeginQuery(target, query_ids[index]);
				index++;
			}
	}

	render();

	for (uint8_t i = 0; i < query_count; i++)
	{
		glEndQuery(targets[i]);
		glGetQueryObjectuiv(
			query_ids[i], GL_QUERY_RESULT,
			reinterpret_cast<GLuint *>(reinterpret_cast<std::byte *>(&data) + offsets[i])
		);
	}
	glDeleteQueries(static_cast<GLsizei>(query_count), query_ids);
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

std::bitset<Renderable::QUERY_COUNT> Renderable::getQueries() const
{
	return queries;
}

void Renderable::setQueries(std::bitset<Renderable::QUERY_COUNT> queries)
{
	this->queries = queries;
}

Renderable::QueryData &Renderable::getQueryData() const
{
	return queryData;
}

} // namespace plp
