
#ifndef SHADER_OBJECT_HPP
#define SHADER_OBJECT_HPP

#include "ObjectGL.hpp"

#include <expected>
#include <filesystem>
#include <map>
#include <optional>

namespace plp
{

enum class ShaderType
{
	VERTEX = GL_VERTEX_SHADER,
	TESS_CONTROL = GL_TESS_CONTROL_SHADER,
	TESS_EVALUATION = GL_TESS_EVALUATION_SHADER,
	GEOMETRY = GL_GEOMETRY_SHADER,
	FRAGMENT = GL_FRAGMENT_SHADER,
	COMPUTE = GL_COMPUTE_SHADER
};

using ShaderMacroMap = std::map<std::string, std::optional<std::string>>;

template <ShaderType T> constexpr bool is_pipeline_shader = T != ShaderType::COMPUTE;

class ShaderBuilder;

/**
 * @brief Represents a Shader created by glCreateShaders
 */
class AbstractShaderObject : public ObjectGL
{

	friend ShaderBuilder;

protected:

	AbstractShaderObject(ShaderType type, std::string const &name);

public:

	AbstractShaderObject(AbstractShaderObject &&other) = default;
	AbstractShaderObject &operator=(AbstractShaderObject &&other) = default;

	~AbstractShaderObject() override;

	[[nodiscard]] ShaderType getType() const noexcept;

	/**
	 * @brief Retrieve the shader's source code
	 * @return The shader's source code
	 */
	[[nodiscard]] std::string getSource() const;

	/**
	 * @brief Return the result of the compilation
	 * This function can be called when the compilation failed or even when it was successful to get
	 * warning messages.
	 * @return The compilation log
	 */
	[[nodiscard]] std::string getCompilationLog() const;

	/**
	 * @brief Output formatted properties of the shader object to out
	 * @see https://registry.khronos.org/OpenGL-Refpages/es3.0/html/glGetShaderiv.xhtml
	 */
	void outputProperties(std::ostream &out) const;

	static std::uint8_t getTypeBit(ShaderType type);

protected:

	[[nodiscard]] bool compile(std::string_view source, ShaderMacroMap const &macros = {}) noexcept;

	[[nodiscard]] bool isCompiled() const;

protected:

	ShaderType type;
	std::string name;
};

class ShaderObject final : public AbstractShaderObject
{

private:

	ShaderObject(ShaderType type, std::string const &name)
		: AbstractShaderObject(type, name)
	{
	}

public:

	std::expected<ShaderObject, std::string> static createFromFile(
		ShaderType type, std::filesystem::path const &path, ShaderMacroMap const &macros = {}
	);

	std::expected<ShaderObject, std::string> static createFromMemory(
		ShaderType type, std::string const &name, std::string_view const &source,
		ShaderMacroMap const &macros = {}
	);
};

class ComputeShaderObject final : public AbstractShaderObject
{

private:

	explicit ComputeShaderObject(std::string const &name)
		: AbstractShaderObject(ShaderType::COMPUTE, name)
	{
	}

public:

	std::expected<ComputeShaderObject, std::string> static createFromFile(
		std::filesystem::path const &path, ShaderMacroMap const &macros = {}
	);

	std::expected<ComputeShaderObject, std::string> static createFromMemory(
		std::string const &name, std::string_view const &source, ShaderMacroMap const &macros = {}
	);
};

} // namespace plp

#endif
