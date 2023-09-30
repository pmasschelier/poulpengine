#include <string_view>

namespace Sources {

constexpr std::string_view COLORS_FRAG = R"(
#version 460 core

in vec3 vertexColor;

out vec4 FragColor;

void main() {
	FragColor = vec4(vertexColor, 1.0);
}
)";


constexpr std::string_view COLORS_VERT = R"(
#version 460 core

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


constexpr std::string_view COLOR_TEXTURE_FRAG = R"(
#version 460 core

in vec2 texCoords;

uniform sampler2D sampler;
uniform vec4 color;

out vec4 FragColor;

void main()
{
	vec4 texel = texture(sampler, texCoords);
	if(texel.a < 0.5)
		discard;
	FragColor = texel;
}

)";


constexpr std::string_view PASSTHROUGH_VERT = R"(
#version 460 core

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


constexpr std::string_view SPRITE2D_VERT = R"(
#version 460 core

layout(location = 0) in vec4 aVertex;

uniform mat4 projection;

out vec2 texCoords;

void main()
{
	gl_Position = projection * vec4(aVertex.xy, 0.0, 1.0);
	texCoords = aVertex.zw;
}
)";


constexpr std::string_view TEXTURE_FRAG = R"(
#version 460 core

in vec2 texCoords;

uniform sampler2D tex;

out vec4 FragColor;

void main() {
	FragColor = texture(tex, texCoords);
}
)";


constexpr std::string_view TEXTURE_VERT = R"(
#version 460 core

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


} // namespace Sources
