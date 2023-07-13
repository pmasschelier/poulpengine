#version 460

in VS_OUT {
	vec3 wPos;
    vec3 wNormal;
};

struct Light {
	uint type; 		// 4 bytes = align 4
	// 12 bytes padding
	vec3 position; 	// 4 * 4 bytes = align 16
	vec3 direction;	// 4 * 4 bytes = align 16
	vec3 color;		// 4 * 4 bytes = align 16
};

layout (std140) uniform Lights
{
	Light lights[128];	// 64 bytes, align 16
	uint nb_lights;		// 4 bytes = align 4
};

layout (std140) uniform Camera
{
	mat4 projection;
	mat4 view;
	mat4 projectionView;
	vec3 position;
};

out vec4 FragColor;

void main()
{
    float ambientStrength = 0.1;
    float ambient = ambientStrength;

	float diff = max(- dot(wNormal, lights[0].direction), 0.0);
	float diffuse = diff;

	vec3 viewDir = normalize(position - wPos);
	vec3 reflectDir = reflect(-lights[0].direction, wNormal);

	float spec = pow(max(-dot(viewDir, reflectDir), 0.0), 32);
	float specularStrength = 0.5;
	float specular = specularStrength * spec; 

	float intensity = ambient + diffuse + specular;
	vec3 objectColor = vec3(1.0, 1.0, 1.0);
	FragColor = vec4(intensity * lights[0].color * objectColor, 1.0);
}