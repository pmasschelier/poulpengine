#version 460

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;

layout (std140) uniform Camera
{
	mat4 projection;
	mat4 view;
	mat4 projectionView;
	vec3 position;
};

out vec3 vertexColor;

void main()
{
    gl_Position = projectionView * vec4(aPos, 1.0);
	vertexColor = aColor;
}  