#ifndef MODEL_HPP
#define MODEL_HPP

#include "RawModel.hpp"
#include "SceneNode.hpp"
#include "Shaders/ProgramPipeline.hpp"
#include "Textures/Texture2D.hpp"

#include <array>

namespace plp {

class Model : public SceneNode {

public:

	static constexpr std::size_t MAX_TEXTURE_UNITS = 16;

	struct Material {
		glm::vec4 ambient;
		glm::vec4 diffuse;
		glm::vec3 specular;
		float shininess;
	};

	static constexpr std::uint32_t PRIMITIVES_GENERATED = 1 << 0;
	static constexpr std::uint32_t TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN = 1 << 1;
	static constexpr std::uint32_t TRANSFORM_FEEDBACK_OVERFLOW = 1 << 2;
	static constexpr std::uint32_t TRANSFORM_FEEDBACK_STREAM_OVERFLOW = 1 << 3;
	static constexpr std::uint32_t SAMPLES_PASSED = 1 << 4;
	static constexpr std::uint32_t ANY_SAMPLES_PASSED = 1 << 5;
	static constexpr std::uint32_t ANY_SAMPLES_PASSED_CONSERVATIVE = 1 << 6;
	static constexpr std::uint32_t TIME_ELAPSED = 1 << 7;
	static constexpr std::uint32_t VERTICES_SUBMITTED = 1 << 8;
	static constexpr std::uint32_t PRIMITIVES_SUBMITTED = 1 << 9;
	static constexpr std::uint32_t VERTEX_SHADER_INVOCATIONS = 1 << 10;
	static constexpr std::uint32_t TESS_CONTROL_SHADER_PATCHES = 1 << 11;
	static constexpr std::uint32_t TESS_EVALUATION_SHADER_INVOCATIONS = 1 << 12;
	static constexpr std::uint32_t GEOMETRY_SHADER_INVOCATIONS = 1 << 13;
	static constexpr std::uint32_t GEOMETRY_SHADER_PRIMITIVES_EMITTED = 1 << 14;
	static constexpr std::uint32_t CLIPPING_INPUT_PRIMITIVES = 1 << 15;
	static constexpr std::uint32_t CLIPPING_OUTPUT_PRIMITIVES = 1 << 16;
	static constexpr std::uint32_t FRAGMENT_SHADER_INVOCATIONS = 1 << 17;
	static constexpr std::uint32_t COMPUTE_SHADER_INVOCATIONS = 1 << 18;

	struct QueryData {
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

	Model  (std::shared_ptr<RawModel> model,
			std::shared_ptr<ShaderProgram> program);

	Model  (std::shared_ptr<RawModel> model,
			std::shared_ptr<ProgramPipeline> pipeline);

	void setRawModel(std::shared_ptr<RawModel> model);

	void setProgram(std::shared_ptr<ShaderProgram> program);

	void setPipeline(std::shared_ptr<ProgramPipeline> pipeline);

	void setMaterial(Material const& material);
	
	void addTexture(std::shared_ptr<Texture2D> const& texture, std::string const& samplerName = "tex", std::size_t unit = 0);

	virtual void render(const std::uint32_t queries = 0, QueryData* data = nullptr);

	void setCullFace(bool activate = true);

	bool getCullFace() const;

protected:

	static void checkTextureUnit(std::size_t unit);

	Model();

	Material material;
	GLuint m_materialUBO{};

	std::shared_ptr<RawModel> model;

	std::shared_ptr<ShaderProgram> program;
	std::shared_ptr<ProgramPipeline> pipeline;

	std::array<std::optional<std::pair<std::string, std::shared_ptr<Texture2D>>>, MAX_TEXTURE_UNITS> textures;
	std::array<GLuint, 16> texturesId;

	bool cullFace = true;
};

}

#endif