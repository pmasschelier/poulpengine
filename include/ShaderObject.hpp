
#ifndef SHADEROBJECT_HPP
#define SHADEROBJECT_HPP

#include <GL/glew.h>

#include <filesystem>

namespace plp {

class ShaderObject {

public:

	ShaderObject(GLenum shaderType);

	ShaderObject(ShaderObject& other) = delete;

	ShaderObject(ShaderObject&& other);

	~ShaderObject();

	bool compile(std::string const& source);

	bool loadFromFile(std::filesystem::path const& filename);

	bool loadFromMemory(std::string const& source, std::string const& name);

    /* \brief Retourne l'id du shader
     * L'id est celui renvoyé par glCreateShader()
     * \return id du shader
     */
    GLuint getID() const { return id; }

protected:

	std::filesystem::path filename;
	GLuint id;
	GLenum type;

};

}

#endif