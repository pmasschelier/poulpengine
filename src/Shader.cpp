#include "Shader.hpp"

namespace plp {

constexpr std::array<GLenum, 6> gl_shader_types = {
	GL_VERTEX_SHADER,
	GL_TESS_CONTROL_SHADER,
	GL_TESS_EVALUATION_SHADER,
	GL_GEOMETRY_SHADER,
	GL_FRAGMENT_SHADER,
	GL_COMPUTE_SHADER
};

static std::string loadFile(std::filesystem::path const& path)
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

Shader::Shader(ShaderFlags flags) : m_ready(false), m_flags(flags)
{

}

Shader::~Shader()
{

	for(shader_t shader : m_shaders)
		glDeleteShader(shader.id);
	
	if(glIsProgram(m_id) == GL_TRUE)
    	glDeleteProgram(m_id);
}

GLuint Shader::compile(GLenum shaderType, std::string const& source)
{
    GLuint shaderID = glCreateShader(shaderType);
    const char* sourcePointer = source.c_str(); // Variable nécessaire parce qu'on ne peut pas récupérer l'adresse d'une lvalue
	glShaderSource(shaderID, 1, &sourcePointer, NULL); // shader id, count, string, length 
	
#ifdef DEBUG
	std::cout << "Compiling shader object n°" << shaderID << std::endl;
#endif
	glCompileShader(shaderID);

	// Vérifie le vertex shader
    GLint Result = GL_FALSE;
	int InfoLogLength;

	glGetShaderiv(shaderID, GL_COMPILE_STATUS, &Result);
	glGetShaderiv(shaderID, GL_INFO_LOG_LENGTH, &InfoLogLength);

	if (InfoLogLength > 0) {
		std::vector<char> shaderErrorMessage(InfoLogLength+1);
		glGetShaderInfoLog(shaderID, InfoLogLength, NULL, &shaderErrorMessage[0]);
        std::cerr << &shaderErrorMessage[0] << std::endl;
	}

    return shaderID;
}

void Shader::addFile(std::filesystem::path const& filename, GLenum shaderType) {
	std::string source = loadFile(filename);

	addSource(source, shaderType, filename);
}

void Shader::addSource(std::string const& source, GLenum shaderType, std::string const& name)
{
	if(std::find(gl_shader_types.begin(), gl_shader_types.end(), shaderType) == gl_shader_types.end()) {
        std::stringstream sstr;
		sstr << "Shader type unknown for: " << name << std::endl;
        throw std::runtime_error(sstr.str());
	}

#ifdef DEBUG
	std::cout << "Reading shader source :" << (name.empty() ? source : name) << std::endl;
#endif
	
	shader_t shader;
	shader.filename = name;
	shader.id = compile(shaderType, source);
	shader.type = shaderType;

	m_shaders.push_back(shader);
}

void Shader::load()
{
	if(glIsProgram(m_id) == GL_TRUE)
    	glDeleteProgram(m_id);

	m_id = glCreateProgram();

	// Link le programme
#ifdef DEBUG
	std::cout << "Linking shader program n°" << m_id << "..." << std::endl;
#endif

	for(shader_t& shader : m_shaders)
		glAttachShader(m_id, shader.id);

	glLinkProgram(m_id);

	// Vérifie le programme
    GLint Result = GL_FALSE;
	glGetProgramiv(m_id, GL_LINK_STATUS, &Result);

	if (!Result){
#ifdef DEBUG
		std::cout << "Error while linking." << std::endl;
#endif
		int InfoLogLength;
		glGetProgramiv(m_id, GL_INFO_LOG_LENGTH, &InfoLogLength);
		std::vector<char> ProgramErrorMessage(InfoLogLength+1);
		glGetProgramInfoLog(m_id, InfoLogLength, NULL, &ProgramErrorMessage[0]);
        std::cerr << &ProgramErrorMessage[0] << std::endl;
	}
	
	for(shader_t& shader : m_shaders)
		glDetachShader(m_id, shader.id);
	
	if(m_flags & USE_CAMERA_INFOS) {
		GLuint blockIndex = glGetUniformBlockIndex(m_id, "Camera");
		glUniformBlockBinding(m_id, blockIndex, CAMERA);
	}

	m_ready = true;
}

bool Shader::ready() const {
	return m_ready;
}

inline GLint Shader::getUniformLocation(std::string const &name) const
{
	// int GetUniformLocation(uint program, const char *name);
	// is equivalent to :
	// glGetProgramResourceLocation(program, UNIFORM, name);
	return glGetUniformLocation(m_id, name.c_str());
}

void Shader::setUniform(const std::string &name, bool value)
{         
    glProgramUniform1i(m_id, getUniformLocation(name), (int)value); 
}

void Shader::setUniform(const std::string &name, int value)
{ 
    glProgramUniform1i(m_id, getUniformLocation(name), value); 
}

void Shader::setUniform(const std::string &name, float value)
{ 
    glProgramUniform1f(m_id, getUniformLocation(name), value); 
}

void Shader::setUniform(const std::string &name, glm::vec2 vec)
{ 
    glProgramUniform2f(m_id, getUniformLocation(name), vec.x, vec.y); 
}

void Shader::setUniform(const std::string &name, glm::vec3 vec)
{ 
    glProgramUniform3f(m_id, getUniformLocation(name), vec.x, vec.y, vec.z); 
}

void Shader::setUniform(const std::string &name, glm::mat4 mat)
{
	glProgramUniformMatrix4fv(m_id, getUniformLocation(name), 1, GL_FALSE, glm::value_ptr(mat));
}

void Shader::bind(GLuint id)
{
	glUseProgram(id);
}

}