#include "LightManager.hpp"
#include "Shaders/ShaderProgram.hpp"

#include <iostream>

namespace plp
{

LightManager::LightManager() : ubo(sizeof(LightsUniformData), BUFFER_WRITE_COHERENT) {
	ubo.bind(ShaderProgram::LIGHTS);

	m_mappedUBO = reinterpret_cast<LightsUniformData*>(ubo.map());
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
