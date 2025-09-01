#include "Shaders/ShaderObject.hpp"

#include "Utils.hpp"

#include <algorithm>
#include <iostream>
#include <print>
#include <ranges>
#include <utility>

namespace plp
{

constexpr std::string_view printShaderType(ShaderType type)
{
	switch (type)
	{
		CASE_VALUE(ShaderType::VERTEX);
		CASE_VALUE(ShaderType::TESS_CONTROL);
		CASE_VALUE(ShaderType::TESS_EVALUATION);
		CASE_VALUE(ShaderType::GEOMETRY);
		CASE_VALUE(ShaderType::FRAGMENT);
		CASE_VALUE(ShaderType::COMPUTE);
	default:
		return "UNKNOWN";
	}
};

std::uint8_t AbstractShaderObject::getTypeBit(ShaderType type)
{
	switch (type)
	{
	case ShaderType::VERTEX:
		return GL_VERTEX_SHADER_BIT;
	case ShaderType::GEOMETRY:
		return GL_GEOMETRY_SHADER_BIT;
	case ShaderType::TESS_CONTROL:
		return GL_TESS_CONTROL_SHADER_BIT;
	case ShaderType::TESS_EVALUATION:
		return GL_TESS_EVALUATION_SHADER_BIT;
	case ShaderType::FRAGMENT:
		return GL_FRAGMENT_SHADER_BIT;
	case ShaderType::COMPUTE:
		return GL_COMPUTE_SHADER_BIT;
	default:
		std::unreachable();
	}
}

AbstractShaderObject::AbstractShaderObject(ShaderType type, std::string const &name)
	: type(type),
	  name(name)
{
	id = glCreateShader(std::to_underlying(type));
#ifndef NDEBUG
	std::cout << "Shader object n°" << id << " created." << std::endl;
#endif
}

AbstractShaderObject::~AbstractShaderObject()
{
	if (glIsShader(id))
	{
		glDeleteShader(id);
#ifndef NDEBUG
		std::cout << "Shader object n°" << id << " deleted." << std::endl;
#endif
	}
}

ShaderType AbstractShaderObject::getType() const noexcept
{
	return type;
}

std::string AbstractShaderObject::getSource() const
{
	GLint length;
	std::string source;
	glGetShaderiv(id, GL_SHADER_SOURCE_LENGTH, &length);
	if (length == 0)
		return source;
	source.resize(length);
	glGetShaderSource(id, length, NULL, source.data());
	return source;
}

std::string AbstractShaderObject::getCompilationLog() const
{
	int log_length;
	std::string msg;
	glGetShaderiv(id, GL_INFO_LOG_LENGTH, &log_length);

	if (log_length <= 1)
		return msg;

	msg.resize(log_length);
	glGetShaderInfoLog(id, log_length, nullptr, &msg[0]);
	return msg;
}

static std::string create_macros_defs(ShaderMacroMap const &macros)
{
	using std::ranges::fold_left;
	using std::views::transform;

	auto macro_lines = macros | transform([](auto const &macro) -> std::string {
		if (macro.second)
			return std::format("#define {} {}\n", macro.first, macro.second.value());
		else
			return std::format("#define {}\n", macro.first);
	});

	return fold_left(macro_lines, std::string{}, std::plus<>{});
}

bool AbstractShaderObject::compile(std::string_view source, ShaderMacroMap const &macros) noexcept
{
	const auto start_first_line = source.find_first_not_of("\n\t\r\f\v");
	source = source.substr(start_first_line);

	const auto end_first_line = source.find_first_of('\n');
	const std::string_view version_line = source.substr(0, end_first_line + 1);
	const std::string_view code = source.substr(end_first_line + 1);
	if (!source.starts_with("#version"))
	{
		std::cerr << "Error: A shader source code must begin with the #version macro ("
				  << version_line << "...)" << std::endl;
		return false;
	}
	if (end_first_line == std::string::npos)
	{
		std::cerr << "Error: A shader source must not be empty" << std::endl;
		return false;
	}
	const std::string macro_defs = create_macros_defs(macros);

	std::cout << "Macro definitions: " << std::endl << macro_defs << std::endl;

	const char *source_array[] = {version_line.data(), macro_defs.c_str(), code.data()};
	const GLint length_array[] = {
		static_cast<GLint>(version_line.size()),
		static_cast<GLint>(macro_defs.size()),
		static_cast<GLint>(code.size()),
	};

	glShaderSource(id, 3, source_array, length_array); // shader id, count, string, length

#ifndef NDEBUG
	std::cout << "Compiling shader object n°" << id << "(" << name << ")..." << std::endl;
#endif
	// TODO: Remove use of the IncludeARB extension
	if (GLEW_ARB_shading_language_include)
		glCompileShaderIncludeARB(id, 0, nullptr, nullptr);
	else
		glCompileShader(id);

	return isCompiled();
}

bool AbstractShaderObject::isCompiled() const
{
	GLint compiled = GL_FALSE;
	glGetShaderiv(id, GL_COMPILE_STATUS, &compiled);
	return compiled;
}

static void printGLShaderParam(
	GLuint id, std::ostream &out, std::pair<GLenum, std::string_view> const &pname, GLenum type
)
{
	GLint param;
	glGetShaderiv(id, pname.first, &param);
	out << "\t" << pname.second << ": ";
	if (type == GL_BOOL)
		out << (param ? "GL_TRUE" : "GL_FALSE");
	else if (type == GL_SHADER_TYPE)
		out << printShaderType(static_cast<ShaderType>(param));
	else
		out << param;
	out << std::endl;
}

#define STR_KEY_VALUE(a) std::pair<GLenum, std::string_view>(a, #a)

void AbstractShaderObject::outputProperties(std::ostream &out) const
{
	out << "Properties of " << name << std::endl;
	printGLShaderParam(id, out, STR_KEY_VALUE(GL_SHADER_TYPE), GL_SHADER_TYPE);
	printGLShaderParam(id, out, STR_KEY_VALUE(GL_DELETE_STATUS), GL_BOOL);
	printGLShaderParam(id, out, STR_KEY_VALUE(GL_COMPILE_STATUS), GL_BOOL);
	printGLShaderParam(id, out, STR_KEY_VALUE(GL_INFO_LOG_LENGTH), GL_INT);
	printGLShaderParam(id, out, STR_KEY_VALUE(GL_SHADER_SOURCE_LENGTH), GL_INT);
	printGLShaderParam(id, out, STR_KEY_VALUE(GL_SPIR_V_BINARY), GL_BOOL);
}

std::expected<ShaderObject, std::string> ShaderObject::createFromFile(
	ShaderType type, std::filesystem::path const &path, ShaderMacroMap const &macros
)
{
	auto content = readFile(path);
	if (!content)
		return std::unexpected(std::string(content.error()));
	return createFromMemory(type, path, content.value(), macros);
}

std::expected<ShaderObject, std::string> ShaderObject::createFromMemory(
	ShaderType type, std::string const &name, std::string_view const &source,
	ShaderMacroMap const &macros
)
{
	if (type == ShaderType::COMPUTE)
		return std::unexpected(
			"Error: Attempt to create a Compute Shader with the ShaderObject factory"
		);
	ShaderObject shader(type, name);
	if (!shader.compile(source, macros))
		return std::unexpected(shader.getCompilationLog());
	return shader;
}

std::expected<ComputeShaderObject, std::string> ComputeShaderObject::createFromFile(
	std::filesystem::path const &path, ShaderMacroMap const &macros
)
{
	auto content = readFile(path);
	if (!content)
		return std::unexpected(std::string(content.error()));
	return createFromMemory(path, content.value(), macros);
}

std::expected<ComputeShaderObject, std::string> ComputeShaderObject::createFromMemory(
	std::string const &name, std::string_view const &source, ShaderMacroMap const &macros
)
{
	ComputeShaderObject shader(name);
	if (!shader.compile(source, macros))
		return std::unexpected(shader.getCompilationLog());
	return shader;
}

#undef STR_KEY_VALUE

} // namespace plp
