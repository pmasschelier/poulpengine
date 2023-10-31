#version 460 core
#extension GL_ARB_shading_language_include : require

in VS_OUT {
	vec3 wPos;
    vec3 wNormal;
	vec2 texCoords;
};

#include "/common/light_casters.glsl"

layout (std140, binding = 0) uniform Camera
{
	mat4 projection; // 4 * 4 * 4 bytes = align 16
	mat4 view; // 4 * 4 * 4 bytes = align 16
	mat4 projectionView; // 4 * 4 * 4 bytes = align 16
	mat4 inversedTransposedView; // 4 * 4 * 4 bytes = align 12
	vec3 position; // 3 * 3 bytes = align 12
	// padding 4
	vec3 billboardHorizontalVector; // 3 * 3 bytes = align 12
	// padding 4
	vec3 billboardVerticalVector; // 3 * 3 bytes = align 12
};

uniform sampler2D tex;

out vec4 FragColor;

void main() {
	vec3 viewDir = normalize(wPos - position);
	vec3 diffuse = texture(tex, texCoords).xyz;
	vec3 color = additivePhongLighting(viewDir, diffuse, diffuse, vec3(0.0), 0.0);
	FragColor = vec4(color, 1.0);
}