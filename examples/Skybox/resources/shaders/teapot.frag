#version 460

in VS_OUT {
	vec3 wPos;
    vec3 wNormal;
};

struct Light {
	uint type; 		// 4 bytes = align 4
	float constant; // 4 bytes = align 4
	float linear; 	// 4 bytes = align 4
	float quadratic; // 4 bytes = align 4
	vec3 position; 	// 4 * 4 bytes = align 16
	vec3 direction;	// 4 * 4 bytes = align 16
	vec3 color;		// 4 * 4 bytes = align 16
};

layout (std140) uniform Lights
{
	uint nb_lights;		// 4 bytes = align 4
	Light lights[32];	// 64 bytes, align 16
};

layout (std140) uniform Camera
{
	mat4 projection; // 4 * 4 * 4 bytes = align 16
	mat4 view; // 4 * 4 * 4 bytes = align 16
	mat4 projectionView; // 4 * 4 * 4 bytes = align 16
	mat4 inversedTransposedView; // 4 * 4 * 4 bytes = align 12
	vec3 position; // 3 * 3 bytes = align 12
};

layout (std140) uniform Material {
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
} material;

out vec4 FragColor;

vec3 CalcLight(Light light, vec3 viewDir)
{
	vec3 lightDir;
	if(light.type == 0)
		lightDir = normalize(wPos - light.position);
	else if(light.type == 1)
		lightDir = normalize(light.direction);
	
	// diffuse shading
	float diff = max(- dot(wNormal, lightDir), 0.0);

	// specular shading
	vec3 reflectDir = reflect(lightDir, wNormal);
	float spec = pow(max(- dot(viewDir, reflectDir), 0.0), material.shininess);

	// attenuation
	float distance    = length(light.position - wPos);
	float attenuation = 1.0 / (light.constant + light.linear * distance + 
					light.quadratic * (distance * distance));
	// combine results

	vec3 ambient  = 0.1 * material.ambient;
	vec3 diffuse  = 1.0 * diff * material.diffuse;
	vec3 specular = 0.5 * spec * material.specular;

	return (ambient + diffuse + specular) * attenuation * light.color;
} 

void main()
{
	vec3 color = vec3(0.0);
	vec3 viewDir = normalize(wPos - position);
	for(uint i = 0; i < nb_lights; i++)
		color += CalcLight(lights[i], viewDir);
	FragColor = vec4(color, 1.0);
}