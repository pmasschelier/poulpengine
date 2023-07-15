
#ifndef SHADEROBJECT_HPP
#define SHADEROBJECT_HPP

#include <GL/glew.h>

#include <filesystem>

namespace plp {

class ShaderProgram;

class ShaderObject {

	friend ShaderProgram;

public:

	/* enum Stage {
		VERTEX_STAGE,
		TESS_CONTROL_STAGE,
		TESS_EVALUATION_STAGE,
		GEOMETRY_STAGE,
		FRAGMENT_STAGE,
		COMPUTE_STAGE,
		NUM_SHADER_STAGE,
	}; */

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

/* constexpr GLenum getGLStage(ShaderObject::Stage stage) {
	switch (stage)
	{
	case 			ShaderObject::VERTEX_STAGE: return GL_VERTEX_SHADER;
	case 	  ShaderObject::TESS_CONTROL_STAGE: return GL_TESS_CONTROL_SHADER;
	case   ShaderObject::TESS_EVALUATION_STAGE: return GL_TESS_EVALUATION_SHADER;
	case 		  ShaderObject::GEOMETRY_STAGE: return GL_GEOMETRY_SHADER;
	case 		  ShaderObject::FRAGMENT_STAGE: return GL_FRAGMENT_SHADER;
	case 		   ShaderObject::COMPUTE_STAGE: return GL_COMPUTE_SHADER;
	default: return 0;
	}
} */

}

#endif