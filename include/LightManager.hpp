#ifndef LIGHTMANAGER_HPP
#define LIGHTMANAGER_HPP

#include "Light.hpp"
#include "MappedBufferStorage.hpp"

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <vector>

namespace plp
{

class LightManager
{
	
public:

	static const std::size_t MAX_LIGHT_NUMBER = 32;

	struct LightsUniformData {
		uint32_t nb_lights = 0;
		uint32_t active = 0;
		uint32_t padding[2];
		Light lights[MAX_LIGHT_NUMBER];
	};

	LightManager();

	bool addLight(Light const& light);

	void setActive(bool active = true);

private:

	std::vector<Light> lights;

	using LightManagerUniformBlock = MappedBufferStorage<LightsUniformData, BUFFER_WRITE_COHERENT>;
	LightManagerUniformBlock ubo;
};

} // namespace plp


#endif