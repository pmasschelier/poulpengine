#ifndef SHADER_HPP
#define SHADER_HPP

#include <array>
#include <unordered_map>
#include <vector>

#include "../Binder.hpp"
#include "Shaders/ShaderObject.hpp"

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>


namespace plp {

class ProgramPipeline;
class ProgramInterface;

class ShaderProgram : public Bindable {

	friend ProgramPipeline;

public:

	enum UniformBlockBindingPoint {
		CAMERA,
		LIGHTS,
		MATERIAL
	};

public:
	ShaderProgram();

	ShaderProgram(ShaderProgram&& other);

	ShaderProgram(ShaderProgram& other) = delete;

    ~ShaderProgram();

	void create();

	static std::shared_ptr<ShaderProgram>
	createStandaloneShaderFromFile(std::filesystem::path const& filename, GLenum shaderType, bool retrievable = false);

	void outputInterface(std::ostream& out) const;

    /* \brief Ajoute un shader au pipeline
     * Charge le fichier source et compile avant de l'ajouter à la liste des shaders
     * \param filename Chemin vers le fichier à charger
     * \param shaderType GL_VERTEX_SHADER, GL_TESS_CONTROL_SHADER, GL_TESS_EVALUATION_SHADER, GL_GEOMETRY_SHADER, GL_FRAGMENT_SHADER, GL_COMPUTE_SHADER
     */
    bool addFile(std::filesystem::path const& filename, GLenum shaderType);

    /* \brief Ajoute un shader au pipeline
     * Compile le code source avant de l'ajouter à la liste des shaders
     * \param filename Code source
     * \param shaderType GL_VERTEX_SHADER, GL_TESS_CONTROL_SHADER, GL_TESS_EVALUATION_SHADER, GL_GEOMETRY_SHADER, GL_FRAGMENT_SHADER, GL_COMPUTE_SHADER
     * \param name nom du shader (facultatif, uniquement à des fins de débogage)
     */
    bool addSource(std::string_view const& source, GLenum shaderType, std::string const& name = "");

    /* \brief Ajoute un shader au pipeline
     * \param shader Shader a ajouter
     */
    bool addShader(std::shared_ptr<ShaderObject> const& shader);

    /* \brief Link le shader
     * Seulement après l'appel de cette fonction le shader est prêt à être utilisé
     */
    bool load(bool separable = false, bool retrievable = false);

    /* \brief Retourne l'id du programme
     * L'id est celui renvoyé par glCreateProgram()
     * \return id du programme
     */
    GLuint getID() const { return m_id; }

    bool linkedSuccessfully() const;

	bool isSeparable() const;

	bool isRetrievable() const;

    bool setUniform(const std::string &name, bool value);  
    bool setUniform(const std::string &name, int value);
	bool setUniform(const std::string &name, unsigned int value);
    bool setUniform(const std::string &name, float value);
	bool setUniform(const std::string &name, glm::vec2 vec);
    bool setUniform(const std::string &name, glm::vec3 vec);
	bool setUniform(const std::string &name, glm::vec4 vec);
    bool setUniform(const std::string &name, glm::mat3 mat);
    bool setUniform(const std::string &name, glm::mat4 mat);

	bool bindUniformBlockToBindingPoint(const std::string& uniformBlockName, const GLuint bindingPoint) const;
	void setTransformFeedbackRecordedVariables(const std::vector<std::string>& recordedVarNames, const GLenum bufferMode = GL_INTERLEAVED_ATTRIBS);

	void outputProperties(std::ostream& out) const;
	void outputInfoLog(std::ostream& out) const;
	static void implementationLimits(std::ostream& out);

	static const std::array<ProgramInterface, 21> PROGRAM_INTERFACES;

private:

	void checkProgramCreated() const;

	GLuint bind(bool save = false) const;

	void unbind(GLuint resetValue = 0) const;

	GLint getUniformLocation(std::string const &name) const;

	static constexpr std::string_view printType(GLenum type);
	
private:
    std::vector<std::shared_ptr<ShaderObject>> m_shaders;

	GLuint m_id{};
	GLuint m_types{};

	bool separable = false;
	bool retrievable = false;

	mutable std::unordered_map<std::string, GLint> locations;
};

}

#endif
