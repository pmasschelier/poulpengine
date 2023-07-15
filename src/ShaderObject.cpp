#include "ShaderObject.hpp"

#include <algorithm>
#include <iostream>
#include <fstream>
#include <map>
#include <utility>
#include <vector>

namespace plp
{

#include "ShaderSources.inl"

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

std::shared_ptr<ShaderObject> ShaderObject::VERTEX_SHADER_PASSTHROUGH;
std::shared_ptr<ShaderObject> ShaderObject::VERTEX_SHADER_COLORS, ShaderObject::FRAGMENT_SHADER_COLORS;
std::shared_ptr<ShaderObject> ShaderObject::VERTEX_SHADER_TEXTURE, ShaderObject::FRAGMENT_SHADER_TEXTURE;

static std::shared_ptr<ShaderObject>
getStaticShader(std::shared_ptr<ShaderObject> shader, GLenum type, std::string_view source, std::string_view name) {
	if(!shader) {
		shader = std::make_shared<ShaderObject>(type);
		shader->loadFromMemory(source, name);
	}
	return shader;
}

std::shared_ptr<ShaderObject> ShaderObject::getVertexShaderPassthrough() {
	return getStaticShader(VERTEX_SHADER_PASSTHROUGH, GL_VERTEX_SHADER, VERTEX_SHADER_PASSTHROUGH_SOURCE, "Passthrough Vertex Shader");
}

std::shared_ptr<ShaderObject> ShaderObject::getVertexShaderColors() {
	return getStaticShader(VERTEX_SHADER_COLORS, GL_VERTEX_SHADER, VERTEX_SHADER_COLORS_SOURCE, "Simple Color Vertex Shader");
}

std::shared_ptr<ShaderObject> ShaderObject::getFragmentShaderColors() {
	return getStaticShader(FRAGMENT_SHADER_COLORS, GL_FRAGMENT_SHADER, FRAGMENT_SHADER_COLORS_SOURCE, "Simple Color Fragment Shader");
}

std::shared_ptr<ShaderObject> ShaderObject::getVertexShaderTexture() {
	return getStaticShader(VERTEX_SHADER_TEXTURE, GL_VERTEX_SHADER, VERTEX_SHADER_TEXTURE_SOURCE, "Simple Texture Vertex Shader");
}

std::shared_ptr<ShaderObject> ShaderObject::getFragmentShaderTexture() {
	return getStaticShader(FRAGMENT_SHADER_TEXTURE, GL_FRAGMENT_SHADER, FRAGMENT_SHADER_TEXTURE_SOURCE, "Simple Texture Fragment Shader");
}

std::string loadFile(std::filesystem::path const& path)
{
    std::string code;
    std::ifstream file(path, std::ios::in);
    std::stringstream sstr;
    
    if(file.is_open()) {
		sstr << file.rdbuf();
		code = sstr.str();
		file.close();
    }
    else{
        sstr << "Impossible d'ouvrir " << path << ", vérifiez que vous êtes dans le bon dossier." << std::endl;
        throw std::runtime_error(sstr.str());
	}

    return code;
}

ShaderObject::ShaderObject(GLenum shaderType) : type(shaderType)
{
	id = glCreateShader(shaderType);
#ifndef NDEBUG
	std::cout << "Shader object n°" << id << " created." << std::endl;
#endif
}

ShaderObject::ShaderObject(ShaderObject&& other)
{
	filename = std::move(other.filename);
	id = std::exchange(other.id, 0);
	type = std::exchange(other.type, 0);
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

bool ShaderObject::compile(std::string_view const& source)
{
    const char* sourcePointer = source.data(); // Variable nécessaire parce qu'on ne peut pas récupérer l'adresse d'une lvalue
	glShaderSource(id, 1, &sourcePointer, NULL); // shader id, count, string, length 
	
#ifdef DEBUG
	std::cout << "Compiling shader object n°" << id << std::endl;
#endif
	glCompileShader(id);

	// Vérifie le vertex shader
    GLint result = isCompiled();

	if (!result)
		outputInfoLog(std::cerr);

    return result;
}

bool ShaderObject::loadFromFile(std::filesystem::path const& filename) {
	std::string source = loadFile(filename);
	return loadFromMemory(source, filename.c_str());
}

inline bool isShaderType(GLenum type) {
	return type == GL_VERTEX_SHADER 
	|| type == GL_TESS_CONTROL_SHADER 
	|| type == GL_TESS_EVALUATION_SHADER 
	|| type == GL_GEOMETRY_SHADER
	|| type == GL_FRAGMENT_SHADER
	|| type == GL_COMPUTE_SHADER;
}

bool ShaderObject::loadFromMemory(std::string_view const& source, std::string_view const& name)
{
#ifndef NDEBUG
	if(!isShaderType(type)) {
        std::stringstream sstr;
		sstr << "Shader type unknown for: " << name << " (type : " << std::hex	 << type << ")" << std::endl;
        return false;
	}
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