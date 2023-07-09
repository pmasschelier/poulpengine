#include "ShaderObject.hpp"

#include <algorithm>
#include <array>
#include <iostream>
#include <fstream>
#include <utility>
#include <vector>

namespace plp
{

#include "ShaderSources.inl"

constexpr std::array<GLenum, 6> gl_shader_types = {
	GL_VERTEX_SHADER,
	GL_TESS_CONTROL_SHADER,
	GL_TESS_EVALUATION_SHADER,
	GL_GEOMETRY_SHADER,
	GL_FRAGMENT_SHADER,
	GL_COMPUTE_SHADER
};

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
#ifdef DEBUG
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
#ifdef DEBUG
		std::cout << "Shader object n°" << id << " deleted." << std::endl;
#endif
	}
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
    GLint Result = GL_FALSE;

	glGetShaderiv(id, GL_COMPILE_STATUS, &Result);

	if (!Result) {
		int InfoLogLength;
		glGetShaderiv(id, GL_INFO_LOG_LENGTH, &InfoLogLength);

		std::vector<char> shaderErrorMessage(InfoLogLength+1);
		glGetShaderInfoLog(id, InfoLogLength, NULL, &shaderErrorMessage[0]);
        std::cerr << &shaderErrorMessage[0] << std::endl;
		return false;
	}

    return true;
}

bool ShaderObject::loadFromFile(std::filesystem::path const& filename) {
	std::string source = loadFile(filename);

	return loadFromMemory(source, filename.c_str());
}

bool ShaderObject::loadFromMemory(std::string_view const& source, std::string_view const& name)
{
#ifdef DEBUG
	if(std::find(gl_shader_types.begin(), gl_shader_types.end(), type) == gl_shader_types.end()) {
        std::stringstream sstr;
		sstr << "Shader type unknown for: " << name << std::endl;
        throw std::runtime_error(sstr.str());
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
	
} // namespace plp