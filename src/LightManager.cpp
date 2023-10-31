#include "LightManager.hpp"
#include "Shaders/ShaderProgram.hpp"

#include <iostream>

namespace plp
{

LightManager::LightManager() : ubo(sizeof(LightsUniformData), BUFFER_WRITE_COHERENT) {
	ubo.bind(ShaderProgram::LIGHTS);

	m_mappedUBO = reinterpret_cast<LightsUniformData*>(ubo.map());
}


bool LightManager::addLight(Light const& light)
{
	std::size_t size = lights.size();
	if(size >= MAX_LIGHT_NUMBER)
		return false;
	
	std::cout << "Add light : type = " << light.type << ", constant = " << light.constant << ", linear = " << light.linear << ", quadratic = " << light.quadratic << std::endl;

	lights.push_back(light);
	m_mappedUBO->lights[size] = light;
	m_mappedUBO->nb_lights = size + 1;
	m_mappedUBO->active = 1;
	
	return true;
}

void LightManager::setActive(bool active)
{
	m_mappedUBO->active = active;
}

} // namespace plp
