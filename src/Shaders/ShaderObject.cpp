#include "Shaders/ShaderObject.hpp"
#include "Utils.hpp"

#include <algorithm>
#include <iostream>
#include <fstream>
#include <map>
#include <utility>
#include <vector>

namespace plp
{

constexpr std::string_view printShaderType(GLenum type) {
	switch(type) {
	CASE_VALUE(GL_VERTEX_SHADER);
	CASE_VALUE(GL_TESS_CONTROL_SHADER);
	CASE_VALUE(GL_TESS_EVALUATION_SHADER);
	CASE_VALUE(GL_GEOMETRY_SHADER);
	CASE_VALUE(GL_FRAGMENT_SHADER);
	CASE_VALUE(GL_COMPUTE_SHADER);
	default: return "UNKNOWN";
	}
};

ShaderObject::ShaderObject(Type shaderType) : type(shaderType)
{
	id = glCreateShader(shaderType);
#ifndef NDEBUG
	std::cout << "Shader object n°" << id << " created." << std::endl;
#endif
}

ShaderObject::~ShaderObject()
{
	if(glIsShader(id)) {
		glDeleteShader(id);
#ifndef NDEBUG
		std::cout << "Shader object n°" << id << " deleted." << std::endl;
#endif
	}
}

void ShaderObject::outputInfoLog(std::ostream& out) const {
	int InfoLogLength;
	glGetShaderiv(id, GL_INFO_LOG_LENGTH, &InfoLogLength);

	std::vector<char> shaderErrorMessage(InfoLogLength+1);
	glGetShaderInfoLog(id, InfoLogLength, NULL, &shaderErrorMessage[0]);
	out << &shaderErrorMessage[0] << std::endl;
}

bool ShaderObject::isCompiled() const
{
    GLint compiled = GL_FALSE;
	glGetShaderiv(id, GL_COMPILE_STATUS, &compiled);
	return compiled;
}

static void printGLShaderParam(GLuint id, std::ostream& out, std::pair<GLenum, std::string_view> const& pname, GLenum type) {
	GLint param;
	glGetShaderiv(id, pname.first, &param);
	out << "\t" << pname.second << ": ";
	if(type == GL_BOOL)
		out << (param ? "GL_TRUE" : "GL_FALSE");
	else if(type == GL_SHADER_TYPE)
		out << printShaderType(param);
	else
		out << param;
	out << std::endl;
}


#define STR_KEY_VALUE(a) std::pair<GLenum, std::string_view>(a, #a)

void ShaderObject::outputProperties(std::ostream& out) const
{
	out << "Properties of " << filename << std::endl;
	printGLShaderParam(id, out, STR_KEY_VALUE(GL_SHADER_TYPE), GL_SHADER_TYPE);
	printGLShaderParam(id, out, STR_KEY_VALUE(GL_DELETE_STATUS), GL_BOOL);
	printGLShaderParam(id, out, STR_KEY_VALUE(GL_COMPILE_STATUS), GL_BOOL);
	printGLShaderParam(id, out, STR_KEY_VALUE(GL_INFO_LOG_LENGTH), GL_INT);
	printGLShaderParam(id, out, STR_KEY_VALUE(GL_SHADER_SOURCE_LENGTH), GL_INT);
	printGLShaderParam(id, out, STR_KEY_VALUE(GL_SPIR_V_BINARY), GL_BOOL);
}

std::optional<ShaderObject>
ShaderObject::createFromFile(Type shaderType, std::filesystem::path const &path)
{
	auto content = readFile(path);
	if(!content) {
		std::cerr << "Error: Failed to read " << path << std::endl;
		return std::nullopt;
	}
	return createFromMemory(shaderType, path, content.value());
}

std::optional<ShaderObject> ShaderObject::createFromMemory(
	Type shaderType, std::string const &name, std::string_view const &source
)
{
	ShaderObject shader(shaderType);
	shader.filename = name;

	const char *sourcePointer =
		source.data(); // Variable nécessaire parce qu'on ne peut pas récupérer l'adresse d'une lvalue
	glShaderSource(shader.id, 1, &sourcePointer, NULL); // shader id, count, string, length

#ifndef NDEBUG
	std::cout << "Compiling shader object n°" << shader.id << "(" << name << ")" << std::endl;
#endif
	if (GLEW_ARB_shading_language_include)
		glCompileShaderIncludeARB(shader.id, 0, nullptr, nullptr);
	else
		glCompileShader(shader.id);

	// Vérifie le vertex shader
	GLint result = shader.isCompiled();

	if (!result)
	{
		shader.outputInfoLog(std::cerr);
		return std::nullopt;
	}
	return shader;
}


#undef STR_KEY_VALUE

} // namespace plp