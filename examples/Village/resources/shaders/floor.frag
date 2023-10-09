#version 460 core

in vec2 texCoords;

uniform sampler2D snow;
uniform sampler2D pavement;
uniform sampler2D path;

out vec4 FragColor;

void main() {
    vec4 snowTexel = texture(snow, texCoords * 20.f);
    vec4 pathTexel = texture(path, texCoords);
    vec4 pavementTexel = texture(pavement, texCoords * 20.f);

    float pathWeight = pathTexel.r;
    float snowWeight = 1.0 - pathWeight;
    vec4 groundColor = pavementTexel*pathWeight + snowTexel*snowWeight;

	FragColor = groundColor;
}