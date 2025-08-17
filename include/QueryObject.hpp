#ifndef QUERY_OBJECT_HPP
#define QUERY_OBJECT_HPP

#include "StaticBufferStorage.hpp"

#include <algorithm>
#include <bitset>
#include <functional>
#include <ranges>
#include <set>
#include <utility>

namespace plp
{

enum class IndexedQueryTarget
{
	PRIMITIVES_GENERATED = GL_PRIMITIVES_GENERATED,
	TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN = GL_TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN,
	TRANSFORM_FEEDBACK_STREAM_OVERFLOW = GL_TRANSFORM_FEEDBACK_STREAM_OVERFLOW,
};

enum class SimpleQueryTarget
{
	TRANSFORM_FEEDBACK_OVERFLOW = GL_TRANSFORM_FEEDBACK_OVERFLOW,
	SAMPLES_PASSED = GL_SAMPLES_PASSED,
	ANY_SAMPLES_PASSED = GL_ANY_SAMPLES_PASSED,
	ANY_SAMPLES_PASSED_CONSERVATIVE = GL_ANY_SAMPLES_PASSED_CONSERVATIVE,
	TIME_ELAPSED = GL_TIME_ELAPSED,
	VERTICES_SUBMITTED = GL_VERTICES_SUBMITTED,
	PRIMITIVES_SUBMITTED = GL_PRIMITIVES_SUBMITTED,
	VERTEX_SHADER_INVOCATIONS = GL_VERTEX_SHADER_INVOCATIONS,
	TESS_CONTROL_SHADER_PATCHES = GL_TESS_CONTROL_SHADER_PATCHES,
	TESS_EVALUATION_SHADER_INVOCATIONS = GL_TESS_EVALUATION_SHADER_INVOCATIONS,
	GEOMETRY_SHADER_INVOCATIONS = GL_GEOMETRY_SHADER_INVOCATIONS,
	GEOMETRY_SHADER_PRIMITIVES_EMITTED = GL_GEOMETRY_SHADER_PRIMITIVES_EMITTED,
	CLIPPING_INPUT_PRIMITIVES = GL_CLIPPING_INPUT_PRIMITIVES,
	CLIPPING_OUTPUT_PRIMITIVES = GL_CLIPPING_OUTPUT_PRIMITIVES,
	FRAGMENT_SHADER_INVOCATIONS = GL_FRAGMENT_SHADER_INVOCATIONS,
	COMPUTE_SHADER_INVOCATIONS = GL_COMPUTE_SHADER_INVOCATIONS,
};

class QueryResult;

class Query
{

public:

	Query(const SimpleQueryTarget target)
		: target_(std::to_underlying(target)) {};

	Query(const IndexedQueryTarget target, const unsigned int index)
		: target_(std::to_underlying(target)),
		  index_(index) {};

	[[nodiscard]] GLenum getTarget() const
	{
		return target_;
	}

	[[nodiscard]] GLuint getIndex() const
	{
		return index_;
	}

	bool operator==(const Query &other) const
	{
		return target_ == other.target_ && index_ == other.index_;
	}

	[[nodiscard]] static QueryResult record(Query const &query, std::function<void()> &&action);

	[[nodiscard]] static std::vector<QueryResult> record(
		std::vector<Query> const &queries, std::function<void()> &&action
	);

	static GLuint getActiveQuery(Query query);

private:

	GLenum target_{};

	GLuint index_{};
};

class QueryResult final : ObjectGL
{
	friend class Query;

public:

	struct Data
	{
		std::uint32_t primitives_generated;
		std::uint32_t transform_feedback_primitives_written;
		std::uint32_t transform_feedback_overflow;
		std::uint32_t transform_feedback_stream_overflow;
		std::uint32_t samples_passed;
		std::uint32_t any_samples_passed;
		std::uint32_t any_samples_passed_conservative;
		std::uint32_t time_elapsed;
		std::uint32_t vertices_submitted;
		std::uint32_t primitives_submitted;
		std::uint32_t vertex_shader_invocations;
		std::uint32_t tess_control_shader_patches;
		std::uint32_t tess_evaluation_shader_invocations;
		std::uint32_t geometry_shader_invocations;
		std::uint32_t geometry_shader_primitives_emitted;
		std::uint32_t clipping_input_primitives;
		std::uint32_t clipping_output_primitives;
		std::uint32_t fragment_shader_invocations;
		std::uint32_t compute_shader_invocations;
	};

	~QueryResult() override
	{
		glDeleteQueries(1, &id);
	}

	QueryResult(const QueryResult &) = delete;
	QueryResult &operator=(QueryResult &) = delete;

	QueryResult(QueryResult &&other) = default;
	QueryResult &operator=(QueryResult &&) = default;

	[[nodiscard]] std::optional<std::uint32_t> get(bool nowait = false) const;
	void get(StaticBufferStorage &buffer, std::size_t offset, bool nowait = false) const;

	static void getAll(std::vector<QueryResult> const &queries, Data *data, bool nowait = false);

private:

	QueryResult(Query query, GLuint id);

	static QueryResult create(Query query, GLuint id);

	void start();

	void stop();

	Query query;
};

} // namespace plp

#endif