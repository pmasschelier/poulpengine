#ifndef POULPENGINE_LIGHT_HPP
#define POULPENGINE_LIGHT_HPP

#include <cstdint>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

namespace plp
{
struct Light
{

	enum Type : std::uint32_t
	{
		POINT,
		DIRECTIONAL,
		SPOT
	};

	static Light Point(
		float constant, float linear, float quadratic, glm::vec4 position, glm::vec3 color
	)
	{
		return {
			.type = Type::POINT,
			.constant = constant,
			.linear = linear,
			.quadratic = quadratic,
			.position = position,
			.ambient = glm::vec4(color * 0.1f, 0.1f),
			.diffuse = glm::vec4(color * 1.0f, 1.0f),
			.specular = glm::vec4(color * 0.5f, 0.5f),
		};
	}

	Type type;
	// ATTENUATION
	float constant = 1.f;
	float linear = 0.f;
	float quadratic = 0.f;
	glm::vec4 position{};
	glm::vec4 direction{};
	glm::vec4 ambient{0.1f};
	glm::vec4 diffuse{1.0f};
	glm::vec4 specular{0.5f};
};

} // namespace plp

#endif // POULPENGINE_LIGHT_HPP
