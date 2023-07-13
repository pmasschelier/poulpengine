
#ifndef SHADEROBJECT_HPP
#define SHADEROBJECT_HPP

#include <GL/glew.h>

#include <filesystem>

namespace plp {

class ShaderProgram;

class ShaderObject {

	friend ShaderProgram;

public:

	ShaderObject(GLenum shaderType);

	ShaderObject(ShaderObject& other) = delete;

	ShaderObject(ShaderObject&& other);

	~ShaderObject();

	bool compile(std::string_view const& source);

	bool loadFromFile(std::filesystem::path const& filename);

	bool loadFromMemory(std::string_view const& source, std::string_view const& name);

	bool isCompiled() const;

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

	static std::shared_ptr<ShaderObject> getVertexShaderPassthrough();
	static std::shared_ptr<ShaderObject> getVertexShaderColors();
	static std::shared_ptr<ShaderObject> getFragmentShaderColors();
	static std::shared_ptr<ShaderObject> getVertexShaderTexture();
	static std::shared_ptr<ShaderObject> getFragmentShaderTexture();

private:

	static std::shared_ptr<ShaderObject> VERTEX_SHADER_PASSTHROUGH;
	static std::shared_ptr<ShaderObject> VERTEX_SHADER_COLORS;
	static std::shared_ptr<ShaderObject> FRAGMENT_SHADER_COLORS;
	static std::shared_ptr<ShaderObject> VERTEX_SHADER_TEXTURE;
	static std::shared_ptr<ShaderObject> FRAGMENT_SHADER_TEXTURE;

protected:

	std::filesystem::path filename;
	GLuint id;
	GLenum type;

};

}

#endif