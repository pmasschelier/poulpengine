#include "QueryObject.hpp"
#include "StaticBufferStorage.hpp"

namespace plp
{

QueryResult::QueryResult(const Query query, const GLuint id)
		: query(query)
{
	this->id = id;
}

QueryResult QueryResult::create(const Query query, const GLuint id)
{
	return QueryResult(query, id);
}

void QueryResult::start()
{
#ifndef NDEBUG
	if (Query::getActiveQuery(query) != 0)
		throw std::runtime_error(
			std::format("A query is already listening target {}", query.getTarget())
		);
#endif
	glBeginQueryIndexed(query.getTarget(), query.getIndex(), id);
}

void QueryResult::stop()
{
	glEndQueryIndexed(static_cast<GLenum>(query.getTarget()), query.getIndex());
}

std::optional<std::uint32_t> QueryResult::get(const bool nowait) const
{
	GLint result = -1;
	glBindBuffer(GL_QUERY_BUFFER, 0);
	glGetQueryObjectiv(id, nowait ? GL_QUERY_RESULT_NO_WAIT : GL_QUERY_RESULT, &result);
	if (result == -1)
		return std::nullopt;
	return result;
}

void QueryResult::get(StaticBufferStorage &buffer, const std::size_t offset, const bool nowait) const
{
	glGetQueryBufferObjectiv(id, buffer.getID(), nowait ? GL_QUERY_RESULT_NO_WAIT : GL_QUERY_RESULT, offset);
}

static std::size_t targetToOffset(const GLenum target)
{
	switch (target) {
	case GL_PRIMITIVES_GENERATED:
		return  offsetof(QueryResult::Data, primitives_generated);
	case GL_TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN:
		return  offsetof(QueryResult::Data, transform_feedback_primitives_written);
	case GL_TRANSFORM_FEEDBACK_OVERFLOW:
		return  offsetof(QueryResult::Data, transform_feedback_overflow);
	case GL_TRANSFORM_FEEDBACK_STREAM_OVERFLOW:
		return  offsetof(QueryResult::Data, transform_feedback_stream_overflow);
	case GL_SAMPLES_PASSED:
		return  offsetof(QueryResult::Data, samples_passed);;
	case GL_ANY_SAMPLES_PASSED:
		return  offsetof(QueryResult::Data, any_samples_passed);
	case GL_ANY_SAMPLES_PASSED_CONSERVATIVE:
		return  offsetof(QueryResult::Data, any_samples_passed_conservative);
	case GL_TIME_ELAPSED:
		return  offsetof(QueryResult::Data, time_elapsed);
			break;
	case GL_VERTICES_SUBMITTED:
		return  offsetof(QueryResult::Data, vertices_submitted);
			break;
	case GL_PRIMITIVES_SUBMITTED:
		return  offsetof(QueryResult::Data, primitives_submitted);
			break;
	case GL_VERTEX_SHADER_INVOCATIONS:
		return  offsetof(QueryResult::Data, vertex_shader_invocations);
			break;
	case GL_TESS_CONTROL_SHADER_PATCHES:
		return  offsetof(QueryResult::Data, tess_control_shader_patches);
			break;
	case GL_TESS_EVALUATION_SHADER_INVOCATIONS:
		return  offsetof(QueryResult::Data, tess_evaluation_shader_invocations);
			break;
	case GL_GEOMETRY_SHADER_INVOCATIONS:
		return  offsetof(QueryResult::Data, geometry_shader_invocations);
			break;
	case GL_GEOMETRY_SHADER_PRIMITIVES_EMITTED:
		return  offsetof(QueryResult::Data, geometry_shader_primitives_emitted);
			break;
	case GL_CLIPPING_INPUT_PRIMITIVES:
		return   offsetof(QueryResult::Data, clipping_input_primitives);
			break;
	case GL_CLIPPING_OUTPUT_PRIMITIVES:
		return  offsetof(QueryResult::Data, clipping_output_primitives);
			break;
	case GL_FRAGMENT_SHADER_INVOCATIONS:
		return  offsetof(QueryResult::Data, fragment_shader_invocations);
			break;
	case GL_COMPUTE_SHADER_INVOCATIONS:
		return  offsetof(QueryResult::Data, compute_shader_invocations);
			break;
	default:
		std::unreachable();
		}
}

void QueryResult::getAll(std::vector<QueryResult> const &results, Data *data, const bool nowait)
{
	glBindBuffer(GL_QUERY_BUFFER, 0);
	for (const QueryResult &result : results)
	{
		const std::size_t offset = targetToOffset(result.query.getTarget());
		// TODO Manage indexed results
		assert(glIsQuery(result.getID()));
		assert(Query::getActiveQuery(result.query) != result.getID());
		glGetQueryObjectiv(
			result.getID(), nowait ? GL_QUERY_RESULT_NO_WAIT : GL_QUERY_RESULT,
			reinterpret_cast<GLint *>(reinterpret_cast<std::byte *>(data) + offset)
		);
	}
}

QueryResult Query::record(Query const &query, std::function<void()> &&action)
{
	GLuint id{};
	glGenQueries(1, &id);
	QueryResult result(query, id);
	result.start();
	action();
	result.stop();
	return result;
}

std::vector<QueryResult> Query::record(std::vector<Query> const &queries, std::function<void()> &&action)
{
	if (queries.empty())
	{
		action();
		return {};
	}
	std::vector<GLuint> ids(queries.size());
	glGenQueries(ids.size(), ids.data());
	std::vector<QueryResult> results;
	results.reserve(queries.size());
	for (const auto &[query, id] : std::views::zip(queries, ids))
		results.push_back(QueryResult(query, id));
	std::ranges::for_each(results, &QueryResult::start);
	action();
	std::ranges::for_each(results, &QueryResult::stop);
	return results;
}

GLuint Query::getActiveQuery(const Query query)
{
	GLint id{};
	glGetQueryIndexediv(query.target_, query.index_, GL_CURRENT_QUERY, &id);
	return id;
}

} // namespace plp