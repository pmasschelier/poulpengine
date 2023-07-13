#include <string_view>

constexpr std::string_view VERTEX_SHADER_PASSTHROUGH_SOURCE = R"(
#version 460

layout (location = 0) in vec3 aPos;

out gl_PerVertex
{
	vec4 gl_Position;
	float gl_PointSize;
	float gl_ClipDistance[];
};

void main()
{
    gl_Position = vec4(aPos, 1.0);
}
)";

constexpr std::string_view VERTEX_SHADER_COLORS_SOURCE = R"(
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

out gl_PerVertex
{
	vec4 gl_Position;
	float gl_PointSize;
	float gl_ClipDistance[];
};

out vec3 vertexColor;

void main()
{
    gl_Position = projectionView * vec4(aPos, 1.0);
	vertexColor = aColor;
}
)";

constexpr std::string_view FRAGMENT_SHADER_COLORS_SOURCE = R"(
#version 460

in vec3 vertexColor;

out vec4 FragColor;

void main() {
	FragColor = vec4(vertexColor, 1.0);
}
)";

constexpr std::string_view VERTEX_SHADER_TEXTURE_SOURCE = R"(
#version 460

layout (location = 0) in vec3 aPos;
layout (location = 2) in vec2 aTex;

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

out vec2 texCoords;

void main()
{
    gl_Position = projectionView * vec4(aPos, 1.0);
	texCoords = aTex;
}
)";

constexpr std::string_view FRAGMENT_SHADER_TEXTURE_SOURCE = R"(
#version 460

in vec2 texCoords;

uniform sampler2D tex;

out vec4 FragColor;

void main() {
	FragColor = texture(tex, texCoords);
}
)";