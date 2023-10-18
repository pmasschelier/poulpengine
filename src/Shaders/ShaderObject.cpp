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

#include "Shaders/ShaderSources.inl"

constexpr std::tuple<ShaderObject::Type, std::string_view, std::string_view> getSource(CommonShaderSource src)
{
	switch(src) {
		case VERTEX_PASSTHROUGH_SOURCE:
			return std::make_tuple(ShaderObject::VERTEX, "Passthrough Vertex Shader", Sources::PASSTHROUGH_VERT);
		case VERTEX_2D_SPRITE_SOURCE:
			return std::make_tuple(ShaderObject::VERTEX, "Simple Sprite Vertex Shader", Sources::SPRITE2D_VERT);
		case FRAGMENT_COLOR_TEXTURE_SOURCE:
			return std::make_tuple(ShaderObject::FRAGMENT, "Simple Texture Color Fragment Shader", Sources::COLOR_TEXTURE_FRAG);
		case VERTEX_COLORS_SOURCE:
			return std::make_tuple(ShaderObject::VERTEX, "Simple Color Vertex Shader", Sources::COLORS_VERT);
		case FRAGMENT_COLORS_SOURCE:
			return std::make_tuple(ShaderObject::FRAGMENT, "Simple Color Fragment Shader", Sources::COLORS_FRAG);
		case VERTEX_TEXTURE_SOURCE:
			return std::make_tuple(ShaderObject::VERTEX, "Simple Texture Vertex Shader", Sources::TEXTURE_VERT);
		case FRAGMENT_TEXTURE_SOURCE:
			return std::make_tuple(ShaderObject::FRAGMENT, "Simple Texture Fragment Shader", Sources::TEXTURE_FRAG);
		case NUM_SHADER_SOURCES:
		default:
			throw std::runtime_error("Common shader couldn't be found");
	}
}

#define CASE_VALUE(a) case a: return #a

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

#undef CASE_VALUE

std::array<std::shared_ptr<ShaderObject>, NUM_SHADER_SOURCES> ShaderObject::common_shaders;

std::shared_ptr<ShaderObject> ShaderObject::getShader(CommonShaderSource num) {
	if(!common_shaders.at(num)) {
		const auto& [type, name, source] = getSource(num);
		auto shader = std::shared_ptr<ShaderObject>(new ShaderObject(type));
		if(!shader->loadFromMemory(source, name))
			throw std::runtime_error("A common shader source couldn't be loaded.");
		common_shaders[num] = shader;
	}
	return common_shaders[num];
}

ShaderObject::ShaderObject(Type shaderType) : type(shaderType)
{
	id = glCreateShader(shaderType);
#ifndef NDEBUG
	std::cout << "Shader object n°" << id << " created." << std::endl;
#endif
}

/* std::shared_ptr<ShaderObject> ShaderObject::createShared(Type shaderType)
{
	return std::shared_ptr<ShaderObject>(new ShaderObject(shaderType));
} */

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

bool ShaderObject::compile(std::string_view const& source)
{
    const char* sourcePointer = source.data(); // Variable nécessaire parce qu'on ne peut pas récupérer l'adresse d'une lvalue
	glShaderSource(id, 1, &sourcePointer, NULL); // shader id, count, string, length 
	
#ifndef NDEBUG
	std::cout << "Compiling shader object n°" << id << std::endl;
#endif
	if(GLEW_ARB_shading_language_include)
		glCompileShaderIncludeARB(id, 0, nullptr, nullptr);
	else
		glCompileShader(id);

	// Vérifie le vertex shader
    GLint result = isCompiled();

	if (!result)
		outputInfoLog(std::cerr);

    return result;
}

bool ShaderObject::loadFromFile(std::filesystem::path const& filename) {
	auto source = readFile(filename);
	return source && loadFromMemory(source.value(), filename.c_str());
}

bool ShaderObject::loadFromMemory(std::string_view const& source, std::string_view const& name)
{
#ifndef NDEBUG
	std::cout << "Reading shader source: " << (name.empty() ? source : name) << std::endl;
#endif
	
	filename = name;
	return compile(source);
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


#undef STR_KEY_VALUE

} // namespace plp