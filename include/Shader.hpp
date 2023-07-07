#ifndef SHADER_HPP
#define SHADER_HPP

#include <algorithm>
#include <array>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <filesystem>

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace plp {

class Shader {

public:

	enum ShaderFlags {
		USE_CAMERA_INFOS = 1 << 0
	};

	enum UniformBlockBindingPoint {
		CAMERA
	};

private:
    struct shader_t{
        std::string filename;
        GLuint id;
        GLenum type;
    };

public:
	Shader(ShaderFlags flags = USE_CAMERA_INFOS);
    ~Shader();

    /* \brief Ajoute un shader au pipeline
     * Charge le fichier source et compile avant de l'ajouter à la liste des shaders
     * \param filename Chemin vers le fichier à charger
     * \param shaderType GL_VERTEX_SHADER, GL_TESS_CONTROL_SHADER, GL_TESS_EVALUATION_SHADER, GL_GEOMETRY_SHADER, GL_FRAGMENT_SHADER, GL_COMPUTE_SHADER
     */
    void addFile(std::filesystem::path const& filename, GLenum shaderType);

    /* \brief Ajoute un shader au pipeline
     * Compile le code source avant de l'ajouter à la liste des shaders
     * \param filename Code source
     * \param shaderType GL_VERTEX_SHADER, GL_TESS_CONTROL_SHADER, GL_TESS_EVALUATION_SHADER, GL_GEOMETRY_SHADER, GL_FRAGMENT_SHADER, GL_COMPUTE_SHADER
     * \param name nom du shader (facultatif, uniquement à des fins de débogage)
     */
    void addSource(std::string const& source, GLenum shaderType, std::string const& name = "");

    /* \brief Link le shader
     * Seulement après l'appel de cette fonction le shader est prêt à être utilisé
     */
    void load();

    /* \brief Retourne l'id du programme
     * L'id est celui renvoyé par glCreateProgram()
     * \return id du programme
     */
    GLuint getID() const {return m_id;}

    /* \brief Renvoie m_ready
     * Renvoie true ssi load() a été appelée
     */
    bool ready() const;

    void setUniform(const std::string &name, bool value);  
    void setUniform(const std::string &name, int value);   
    void setUniform(const std::string &name, float value);
	void setUniform(const std::string &name, glm::vec2 vec);
    void setUniform(const std::string &name, glm::vec3 vec);
    void setUniform(const std::string &name, glm::mat4 mat);

	static void bind(GLuint id);

private:

	GLint getUniformLocation(std::string const &name) const;

    static GLuint compile(GLenum shaderType, std::string const& source);
	
private:
    std::vector<shader_t> m_shaders;

	GLuint m_id;
    bool m_ready;
	ShaderFlags m_flags;
};

}

#endif
