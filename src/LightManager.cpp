#include "LightManager.hpp"
#include "Shaders/ShaderProgram.hpp"

#include <iostream>

namespace plp
{

LightManager::~LightManager() {
	if(glIsBuffer(m_UBO)){
		glUnmapNamedBuffer(m_UBO);
		glDeleteBuffers(1, &m_UBO);
	}
}

constexpr GLbitfield 
	mapping_flags = GL_MAP_WRITE_BIT | GL_MAP_READ_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT,
	storage_flags = GL_DYNAMIC_STORAGE_BIT | mapping_flags;

LightManager::LightManager() {
	glCreateBuffers(1, &m_UBO);
	glNamedBufferStorage(m_UBO, sizeof(LightsUniformData), nullptr, storage_flags);
	glBindBufferBase(GL_UNIFORM_BUFFER, ShaderProgram::LIGHTS, m_UBO);

	m_mappedUBO = reinterpret_cast<LightsUniformData*>(glMapNamedBuffer(m_UBO, GL_WRITE_ONLY));
}


bool LightManager::addDirectionalLight(glm::vec3 direction, glm::vec3 color)
{
	std::size_t size = lights.size();
	if(size >= MAX_LIGHT_NUMBER)
		return false;

	Light light = {
		.type = DIRECTIONAL,
		.direction = glm::vec4(glm::normalize(direction), 0.0),
		.color = glm::vec4(color, 1.0)
	};

	lights.push_back(light);
	m_mappedUBO->lights[size] = light;
	m_mappedUBO->nb_lights = size + 1;
	
	return true;
}

} // namespace plp
