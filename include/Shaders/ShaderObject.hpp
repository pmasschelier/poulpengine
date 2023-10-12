
#ifndef SHADEROBJECT_HPP
#define SHADEROBJECT_HPP

#include <GL/glew.h>

#include <array>
#include <filesystem>

namespace plp {

enum CommonShaderSource {
	VERTEX_PASSTHROUGH_SOURCE,
	VERTEX_2D_SPRITE_SOURCE,
	FRAGMENT_COLOR_TEXTURE_SOURCE,
	VERTEX_COLORS_SOURCE,
	FRAGMENT_COLORS_SOURCE,
	VERTEX_TEXTURE_SOURCE,
	FRAGMENT_TEXTURE_SOURCE,
	NUM_SHADER_SOURCES
};

class ShaderProgram;

class ShaderObject {

	friend ShaderProgram;

public:

	ShaderObject(GLenum shaderType);

	ShaderObject(ShaderObject& other) = delete;

	ShaderObject(ShaderObject&& other);

	~ShaderObject();

	[[nodiscard]] bool compile(std::string_view const& source);

	[[nodiscard]] bool loadFromFile(std::filesystem::path const& filename);

	[[nodiscard]] bool loadFromMemory(std::string_view const& source, std::string_view const& name);

	[[nodiscard]] bool isCompiled() const;

    /** @brief Retourne l'id du shader
     * L'id est celui renvoyé par glCreateShader()
     * @return id du shader
     */
    GLuint getID() const { return id; }

	/** @brief Output formatted properties of the shader object to out
	 * @see https://registry.khronos.org/OpenGL-Refpages/es3.0/html/glGetShaderiv.xhtml
	 */
	void outputProperties(std::ostream& out) const;

	void outputInfoLog(std::ostream& out) const;

	static std::shared_ptr<ShaderObject> getShader(CommonShaderSource num);

private:

	static std::array<std::shared_ptr<ShaderObject>, NUM_SHADER_SOURCES> common_shaders;

protected:

	std::filesystem::path filename;
	GLuint id;
	GLenum type;

};

}

#endif