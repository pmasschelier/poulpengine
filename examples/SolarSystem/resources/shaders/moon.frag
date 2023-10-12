#version 330 core
out vec4 FragColor;

in vec2 texCoord;
in vec3 worldPosition;

uniform vec3 moonPos;
uniform float moonRadius;
uniform sampler2D moonTexture;

void main()
{   
	float ratio = max(-dot(normalize(worldPosition - moonPos), normalize(worldPosition)), 0.0);
    FragColor = texture(moonTexture, texCoord) * ratio;
}