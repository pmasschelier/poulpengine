#include "ShaderProgram.hpp"

#include <algorithm>
#include <array>
#include <iostream>
#include <map>
#include <ranges>
#include <utility>



namespace plp
{

ShaderProgram::ShaderProgram() : m_ready(false)
{
}

ShaderProgram::ShaderProgram(ShaderProgram &&other) : m_shaders(std::move(other.m_shaders)),
														m_id(std::exchange(other.m_id, 0)),
														m_ready(std::exchange(other.m_ready, false))
{
}

void ShaderProgram::outputInterface(std::ostream &out) const
{
	GLint nb_active, max_name_length;
	for (ProgramInterface const &interface : PROGRAM_INTERFACES)
	{
		glGetProgramInterfaceiv(m_id, interface.pname, GL_ACTIVE_RESOURCES, &nb_active);
		if(nb_active == 0)
			continue;
		out << "Number of ressources for interface " << interface.name << ": " << nb_active << std::endl;

		if (interface.pname != GL_ATOMIC_COUNTER_BUFFER && interface.pname != GL_TRANSFORM_FEEDBACK_BUFFER)
			glGetProgramInterfaceiv(m_id, interface.pname, GL_MAX_NAME_LENGTH, &max_name_length);
		char name[max_name_length];

		std::vector<GLenum> props;
		std::transform(
			interface.props.cbegin(),
			interface.props.cend(),
			std::back_insert_iterator(props),
			[](ProgramInterface::Prop const &p)
			{ return p.pname; });

		bool active_prop = std::find(props.cbegin(), props.cend(), GL_ACTIVE_VARIABLES) != props.cend();
		GLint params[props.size()];

		for (int i = 0; i < nb_active; i++)
		{
			glGetProgramResourceName(m_id, interface.pname, i, max_name_length, nullptr, name);
			out << "\t" << i << ": " << name << std::endl;

			// GLint *params;
			std::size_t params_size{props.size()};
			if (active_prop)
			{
				const GLenum NUM_ACTIVE_VARIABLES_PROP = GL_NUM_ACTIVE_VARIABLES;
				const GLenum ACTIVE_VARIABLES = GL_ACTIVE_VARIABLES;
				GLint nb_active_var;
				glGetProgramResourceiv(m_id, interface.pname, i, 1, &NUM_ACTIVE_VARIABLES_PROP, sizeof(GLint), nullptr, &nb_active_var);
				GLsizei length;
				GLint active_vars[nb_active_var];
				glGetProgramResourceiv(m_id, interface.pname, i, 1, &ACTIVE_VARIABLES, nb_active_var * sizeof(GLint), &length, active_vars);
				out << "\t\tGL_ACTIVE_VARIABLES : ";
				for(int j = 0; j < nb_active_var; j++)
					out << active_vars[j] << ", ";
				out << std::endl;
			}

			GLsizei length;
			GLint params[params_size];
			glGetProgramResourceiv(m_id, interface.pname, i, props.size(), props.data(), params_size * sizeof(GLint), &length, params);
			
			for (std::size_t pindex{}; pindex < interface.props.size(); pindex++)
			{
				ProgramInterface::Prop const& p = interface.props[pindex];
				if(p.pname == GL_ACTIVE_VARIABLES || p.pname == GL_NAME_LENGTH)
					continue;
				if(params[pindex] == 0 && (
					p.pname == GL_REFERENCED_BY_COMPUTE_SHADER
				 || p.pname == GL_REFERENCED_BY_VERTEX_SHADER
				 || p.pname == GL_REFERENCED_BY_TESS_CONTROL_SHADER
				 || p.pname == GL_REFERENCED_BY_TESS_EVALUATION_SHADER
				 || p.pname == GL_REFERENCED_BY_GEOMETRY_SHADER
				 || p.pname == GL_REFERENCED_BY_FRAGMENT_SHADER))
					continue;
				if(p.pname == GL_ARRAY_SIZE && params[pindex] == 1)
					continue;
				if(p.pname == GL_ARRAY_STRIDE && params[pindex] == 0)
					continue;
				if(p.pname == GL_BLOCK_INDEX && params[pindex] == -1)
					continue;
				if(p.pname == GL_ATOMIC_COUNTER_BUFFER_INDEX && params[pindex] == -1)
					continue;
				if(p.pname == GL_TYPE)
					out << "\t\t" << p.name << ": " << TYPES.at(params[pindex]);
				else
					out << "\t\t" << p.name << ": " << params[pindex];
				out << std::endl;
			}
		}
	}
}

std::string loadFile(std::filesystem::path const &path);

bool ShaderProgram::checkLink() const
{
	// Link check
	GLint result = GL_FALSE;
	glGetProgramiv(m_id, GL_LINK_STATUS, &result);

	if (!result)
	{
#ifdef DEBUG
		std::cout << "Error while linking." << std::endl;
#endif
		int InfoLogLength;
		glGetProgramiv(m_id, GL_INFO_LOG_LENGTH, &InfoLogLength);
		std::vector<char> ProgramErrorMessage(InfoLogLength + 1);
		glGetProgramInfoLog(m_id, InfoLogLength, NULL, &ProgramErrorMessage[0]);
		std::cerr << &ProgramErrorMessage[0] << std::endl;
	}
	return result;
}

std::optional<ShaderProgram> ShaderProgram::createStandaloneShaderFromFile(std::filesystem::path const &filename, GLenum shaderType)
{
	ShaderProgram program;
	const char *source = loadFile(filename).c_str();
	program.m_id = glCreateShaderProgramv(shaderType, 1, &source);
	return program.checkLink() ? std::optional(std::move(program)) : std::nullopt;
}

void ShaderProgram::addFile(std::filesystem::path const &filename, GLenum shaderType)
{
	m_shaders.push_back(std::make_shared<ShaderObject>(shaderType));
	m_shaders.back()->loadFromFile(filename);
}

void ShaderProgram::addSource(std::string_view const &source, GLenum shaderType, std::string const &name)
{
	m_shaders.push_back(std::make_shared<ShaderObject>(shaderType));
	m_shaders.back()->loadFromMemory(source, name);
}

void ShaderProgram::addShader(std::shared_ptr<ShaderObject> const& shader)
{
	m_shaders.push_back(shader);
}

ShaderProgram::~ShaderProgram()
{
	if (glIsProgram(m_id) == GL_TRUE)
		// if m_id is not a value generated by OpenGL a GL_INVALID_VALUE would be generated
		glDeleteProgram(m_id);
	// see: https://registry.khronos.org/OpenGL-Refpages/gl4/html/glDeleteProgram.xhtml
}

bool ShaderProgram::load(bool separable, bool retrievable)
{
	if (glIsProgram(m_id) == GL_TRUE)
		glDeleteProgram(m_id);

	m_id = glCreateProgram();

	// Link the program
#ifdef DEBUG
	std::cout << "Linking shader program n°" << m_id << "..." << std::endl;
#endif

	for (auto &shader : m_shaders)
	{
#ifdef DEBUG
		std::cout << "Attach shader object n°" << shader->getID() << "..." << std::endl;
#endif
		glAttachShader(m_id, shader->getID());
	}

	// can the program be bound for individual pipeline stages using UseProgramStages ?
	if (separable)
		glProgramParameteri(m_id, GL_PROGRAM_SEPARABLE, GL_TRUE);
	// can the program binary be retrieved later ?
	if (retrievable)
		glProgramParameteri(m_id, GL_PROGRAM_BINARY_RETRIEVABLE_HINT, GL_TRUE);

	glLinkProgram(m_id);

	if (!checkLink())
		return false;

	for (auto& shader : m_shaders)
		glDetachShader(m_id, shader->getID());

	GLuint blockIndex = glGetUniformBlockIndex(m_id, "Camera");
	if (blockIndex != GL_INVALID_INDEX)
		glUniformBlockBinding(m_id, blockIndex, CAMERA);

	m_ready = true;
	return true;
}

bool ShaderProgram::ready() const
{
	return m_ready;
}

inline GLint ShaderProgram::getUniformLocation(std::string const &name) const
{
	// int GetUniformLocation(uint program, const char *name);
	// is equivalent to :
	// glGetProgramResourceLocation(program, UNIFORM, name);
	return glGetUniformLocation(m_id, name.c_str());
}

void ShaderProgram::setUniform(const std::string &name, bool value)
{
	glProgramUniform1i(m_id, getUniformLocation(name), (int)value);
}

void ShaderProgram::setUniform(const std::string &name, int value)
{
	glProgramUniform1i(m_id, getUniformLocation(name), value);
}

void ShaderProgram::setUniform(const std::string &name, float value)
{
	glProgramUniform1f(m_id, getUniformLocation(name), value);
}

void ShaderProgram::setUniform(const std::string &name, glm::vec2 vec)
{
	glProgramUniform2f(m_id, getUniformLocation(name), vec.x, vec.y);
}

void ShaderProgram::setUniform(const std::string &name, glm::vec3 vec)
{
	glProgramUniform3f(m_id, getUniformLocation(name), vec.x, vec.y, vec.z);
}

void ShaderProgram::setUniform(const std::string &name, glm::mat4 mat)
{
	glProgramUniformMatrix4fv(m_id, getUniformLocation(name), 1, GL_FALSE, glm::value_ptr(mat));
}

void ShaderProgram::bind(GLuint id)
{
	glUseProgram(id);
}

}