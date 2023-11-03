#ifndef SHADER_BUILDER_HPP
#define SHADER_BUILDER_HPP

#include "TransformFeedbackShaderProgram.hpp"

#include <map>

namespace plp
{

enum CommonModuleSource {
	RANDOM_GLSL_SOURCE,
	LIGHT_CASTERS_GLSL_SOURCE,
};

class ShaderBuilder
{

public:

	/* \brief Ajoute un shader au pipeline
     * Charge le fichier source et compile avant de l'ajouter à la liste des shaders
     * \param filename Chemin vers le fichier à charger
     * \param shaderType GL_VERTEX_SHADER, GL_TESS_CONTROL_SHADER, GL_TESS_EVALUATION_SHADER, GL_GEOMETRY_SHADER, GL_FRAGMENT_SHADER, GL_COMPUTE_SHADER
     */
    Opt<ShaderObject> addFile(ShaderObject::Type shaderType, std::filesystem::path const &filename);

    /* \brief Ajoute un shader au pipeline
     * Compile le code source avant de l'ajouter à la liste des shaders
     * \param filename Code source
     * \param shaderType GL_VERTEX_SHADER, GL_TESS_CONTROL_SHADER, GL_TESS_EVALUATION_SHADER, GL_GEOMETRY_SHADER, GL_FRAGMENT_SHADER, GL_COMPUTE_SHADER
     * \param name nom du shader (facultatif, uniquement à des fins de débogage)
     */
    Opt<ShaderObject> addSource(ShaderObject::Type shaderType, std::string const &name, std::string_view const &source);

    /* \brief Ajoute un shader au pipeline
     * \param shader Shader a ajouter
     */
    bool addShader(std::shared_ptr<ShaderObject> const& shader);

	void clear();

	[[nodiscard]] std::optional<ShaderProgram> createProgram(bool separable = false, bool retrievable = false);

	[[nodiscard]] std::optional<TransformFeedbackShaderProgram>
	createTransformFeedbackProgram(PrimitiveType recordedPrimitive, std::vector<std::string> const& recordedAttributesNames, bool separable = false, bool retrievable = false);

	[[nodiscard]] static Opt<ShaderProgram>
	createStandaloneShaderFromFile(ShaderObject::Type shaderType, std::filesystem::path const& filename, bool retrievable = false);

	[[nodiscard]] static std::optional<ShaderObject> createShaderFromFile(ShaderObject::Type shaderType, std::filesystem::path const& path);

	[[nodiscard]] static std::optional<ShaderObject> createShaderFromMemory(ShaderObject::Type shaderType, std::string const& name, std::string_view const& source);

	[[nodiscard]] static bool loadCommonModule(std::string const &virtual_filename, CommonModuleSource source);

	[[nodiscard]] static bool loadModule(std::string const& virtual_filename, std::filesystem::path const& path);

	static std::shared_ptr<ShaderObject> getShader(CommonShaderSource num);

private:

	bool linkProgram(ShaderProgram& program, bool separable, bool retrievable);

	static std::array<std::shared_ptr<ShaderObject>, NUM_SHADER_SOURCES> common_shaders;

	std::vector<std::shared_ptr<ShaderObject>> objects;

	GLuint types{};

	static std::map<std::string, std::filesystem::path> modulesLoaded;


};

} // namespace plp


#endif