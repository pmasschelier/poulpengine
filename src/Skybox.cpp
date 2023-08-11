#include "Skybox.hpp"

namespace plp {

ShaderProgram Skybox::shader;

static const std::string vertexShader = R"(
#version 460

layout (location = 0) in vec3 aPos;

layout (std140) uniform Camera
{
	mat4 projection;
	mat4 view;
	mat4 projectionView;
	vec3 position;
};

out gl_PerVertex
{
	vec4 gl_Position;
	float gl_PointSize;
	float gl_ClipDistance[];
};

out vec3 texCoords;

void main()
{
    vec4 MVPpos = projection * mat4(mat3(view)) * vec4(aPos, 1.0);
    gl_Position = MVPpos.xyww; // On fait z=1 ainsi la skybox perd tous les tests de profondeur
    texCoords = aPos;
};
)";

static const std::string fragmentShader = R"(
#version 460

in vec3 texCoords;

out vec4 FragColor;

uniform samplerCube cubeTexture;

void main()
{
    FragColor = texture(cubeTexture, texCoords);
};
)";

Skybox::Skybox()
{
    if(!shader.linkedSuccessfully()) {
        shader.addSource(vertexShader, GL_VERTEX_SHADER, "Default Skybox Vertex Shader");
        shader.addSource(fragmentShader, GL_FRAGMENT_SHADER, "Default Skybox Fragment Shader");
        shader.load();
    }

	Cube::createNudeCube();
}

void Skybox::setCubemapTexture(std::shared_ptr<CubemapTexture> cubemapTex)
{
    m_cubemapTex = cubemapTex;
}

bool Skybox::loadFromFiles(std::array<std::string, 6> const& filenames)
{
	m_cubemapTex = std::make_shared<CubemapTexture>();
    bool result = m_cubemapTex->loadFromFiles(filenames);
    if(result) {
        m_cubemapTex->setSmooth(true);
        return true;
    }
    return false;
}

void Skybox::render() const
{
    // Utilise le shader
	glUseProgram(shader.getID());

    glDepthFunc(GL_LEQUAL);
    glCullFace(GL_FRONT);

	glBindTextureUnit(0, m_cubemapTex->getNativeHandle());

	glBindVertexArray(Cube::createNudeCube()->getVAO());

	glDrawArrays(GL_TRIANGLES, 0, Cube::createNudeCube()->getSize());
	
	glBindVertexArray(0);

	glBindTextureUnit(0, 0);
	
    glCullFace(GL_BACK);
    glDepthFunc(GL_LESS);
	
    glUseProgram(0);
}

}