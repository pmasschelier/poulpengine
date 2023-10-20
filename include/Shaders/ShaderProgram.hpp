#ifndef SHADER_HPP
#define SHADER_HPP

#include <array>
#include <functional>
#include <unordered_map>
#include <vector>

#include "Binder.hpp"
#include "Utils.hpp"
#include "Shaders/ShaderObject.hpp"

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>


namespace plp {

class ProgramPipeline;
class ProgramInterface;
class ShaderBuilder;

class ShaderProgram : public Bindable {

	friend ProgramPipeline;
	friend ShaderBuilder;

public:

	enum UniformBlockBindingPoint {
		CAMERA,
		LIGHTS,
		MATERIAL,
		PARTICLE_SYSTEM_PARAMETERS
	};

protected:

	ShaderProgram();

	// static std::shared_ptr<ShaderProgram> createShared();

public:

	ShaderProgram(ShaderProgram& other) = delete;
	ShaderProgram& operator=(ShaderProgram const& other) = delete;

	ShaderProgram(ShaderProgram&& other) = default;
	ShaderProgram& operator=(ShaderProgram&& other) = default;

	void outputInterface(std::ostream& out) const;

    /* \brief Retourne l'id du programme
     * L'id est celui renvoyé par glCreateProgram()
     * \return id du programme
     */
    GLuint getID() const { return id; }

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

	void outputProperties(std::ostream& out) const;
	void outputInfoLog(std::ostream& out) const;
	static void implementationLimits(std::ostream& out);

	static const std::array<ProgramInterface, 21> PROGRAM_INTERFACES;

	void bind(std::function<void()> const& action, bool save = false) const;

protected:

	// void unbind(GLuint resetValue = 0) const;

	GLint getUniformLocation(std::string const &name) const;

	static constexpr std::string_view printType(GLenum type);
	
private:
	GLuint id{};
	GLuint types{};

	bool separable = false;
	bool retrievable = false;

	mutable std::unordered_map<std::string, GLint> locations;
};

}

#endif
