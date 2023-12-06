
#ifndef SHADEROBJECT_HPP
#define SHADEROBJECT_HPP

#include "ObjectGL.hpp"

#include <array>
#include <filesystem>
#include <optional>

namespace plp {

class ShaderBuilder;

class ShaderObject : public ObjectGL {

	friend ShaderBuilder;

public:

	enum Type {
		VERTEX = GL_VERTEX_SHADER,
		TESS_CONTROL = GL_TESS_CONTROL_SHADER,
		TESS_EVAL = GL_TESS_EVALUATION_SHADER,
		GEOMETRY = GL_GEOMETRY_SHADER,
		FRAGMENT = GL_FRAGMENT_SHADER,
	};

private:

	ShaderObject(Type shaderType);

	ShaderObject(ShaderObject& other) = delete;
	ShaderObject& operator=(ShaderObject& other) = delete;

public:

	ShaderObject(ShaderObject&& other) = default;
	ShaderObject& operator=(ShaderObject&& other) = default;

	~ShaderObject();

	[[nodiscard]] Type getType() const { return type; }

	/** @brief Output formatted properties of the shader object to out
	 * @see https://registry.khronos.org/OpenGL-Refpages/es3.0/html/glGetShaderiv.xhtml
	 */
	void outputProperties(std::ostream& out) const;

	void outputInfoLog(std::ostream& out) const;

	[[nodiscard]] std::optional<ShaderObject>
	static createFromFile(Type shaderType, std::filesystem::path const &path);

	[[nodiscard]] std::optional<ShaderObject>
	static createFromMemory(Type shaderType, std::string const &name, std::string_view const &source);

private:

	[[nodiscard]] bool isCompiled() const;

protected:

	Type type;
	std::filesystem::path filename;

};

}

#endif