#include <string_view>

namespace Sources {

constexpr std::string_view VERTEX_PASSTHROUGH = R"(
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

constexpr std::string_view VERTEX_COLORS = R"(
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

constexpr std::string_view FRAGMENT_COLORS = R"(
#version 460

in vec3 vertexColor;

out vec4 FragColor;

void main() {
	FragColor = vec4(vertexColor, 1.0);
}
)";

constexpr std::string_view VERTEX_TEXTURE = R"(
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

constexpr std::string_view FRAGMENT_TEXTURE = R"(
#version 460

in vec2 texCoords;

uniform sampler2D tex;

out vec4 FragColor;

void main() {
	FragColor = texture(tex, texCoords);
}
)";

}

constexpr std::tuple<int, std::string_view, std::string_view> getSource(CommonShaderSource src)
{
	switch(src) {
		case VERTEX_PASSTHROUGH_SOURCE:
			return std::make_tuple(GL_VERTEX_SHADER, "Passthrough Vertex Shader", Sources::VERTEX_PASSTHROUGH);
		case VERTEX_COLORS_SOURCE:
			return std::make_tuple(GL_VERTEX_SHADER, "Simple Color Vertex Shader", Sources::VERTEX_COLORS);
		case FRAGMENT_COLORS_SOURCE:
			return std::make_tuple(GL_FRAGMENT_SHADER, "Simple Color Fragment Shader", Sources::FRAGMENT_COLORS);
		case VERTEX_TEXTURE_SOURCE:
			return std::make_tuple(GL_VERTEX_SHADER, "Simple Texture Vertex Shader", Sources::VERTEX_TEXTURE);
		case FRAGMENT_TEXTURE_SOURCE:
			return std::make_tuple(GL_FRAGMENT_SHADER, "Simple Texture Fragment Shader", Sources::FRAGMENT_TEXTURE);
		case NUM_SHADER_SOURCES:
		default:
			throw std::runtime_error("Common shader couldn't be found");
	}
}