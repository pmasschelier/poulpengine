#version 460 core

layout (location = 0) in vec3 aPos;
layout (location = 2) in vec2 aTex;
layout (location = 3) in vec3 aNormal;

out VS_OUT {
	vec3 wPos;
    vec3 wNormal;
	vec2 texCoords;
};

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


out gl_PerVertex
{
	vec4 gl_Position;
	float gl_PointSize;
	float gl_ClipDistance[];
};

layout (location = 8) in mat4 model;
layout (location = 12) in mat3 inversedTransposedModel;

void main()
{
    gl_Position = projectionView * model * vec4(aPos, 1.0);
	wPos = vec3(model * vec4(aPos, 1.0));
	wNormal = normalize(inversedTransposedModel * aNormal);
	texCoords = aTex;
}