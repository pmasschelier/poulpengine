#ifndef LIGHTMANAGER_HPP
#define LIGHTMANAGER_HPP

#include <glm/glm.hpp>
#include <GL/glew.h>

#include <vector>

#include "StaticBufferStorage.hpp"

namespace plp
{

class LightManager
{
	
public:

	static const std::size_t MAX_LIGHT_NUMBER = 32;

	enum LightType {
		POINT,
		DIRECTIONAL,
		SPOT
	};

	struct Light {
		uint32_t type{};
		uint32_t padding[3] = {};
		glm::vec4 position{};
		glm::vec4 direction{};
		glm::vec4 color{};
	};

	struct LightsUniformData {
		uint32_t nb_lights;
		uint32_t padding[3];
		Light lights[MAX_LIGHT_NUMBER];
	};

	LightManager();

	~LightManager();

	bool addDirectionalLight(glm::vec3 direction, glm::vec3 color);

private:

	void updateStorage();

	std::vector<Light> lights;

	StaticBufferStorage<UNIFORM_BUFFER> ubo;
	LightsUniformData* m_mappedUBO{};
};

} // namespace plp


#endif