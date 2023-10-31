struct Light {
	uint type; 		// 4 bytes = align 4
	float constant; // 4 bytes = align 4
	float linear; 	// 4 bytes = align 4
	float quadratic; // 4 bytes = align 4
	vec3 position; 	// 4 * 4 bytes = align 16
	vec3 direction;	// 4 * 4 bytes = align 16
	vec3 color;		// 4 * 4 bytes = align 16
};

layout (std140, binding = 1) uniform Lights
{
	uint nb_lights;		// 4 bytes = align 4
	Light lights[32];	// 64 bytes, align 16
};

layout (std140, binding = 2) uniform Material {
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
} material;

const uint POINT_LIGHT = 0;
const uint DIRECTIONAL_LIGHT = 1;

vec3 calcLight(uint index, vec3 viewDir)
{
	vec3 lightDir;
	uint type = lights[index].type;
	float constant = lights[index].constant;
	float linear = lights[index].linear;
	float quadratic = lights[index].quadratic;
	vec3 position = lights[index].position;
	vec3 direction = lights[index].direction;
	vec3 color = lights[index].color;

	if(type == POINT_LIGHT)
		lightDir = normalize(wPos - position);
	else if(type == DIRECTIONAL_LIGHT)
		lightDir = normalize(direction);
	
	// diffuse shading
	float diff = max(- dot(wNormal, lightDir), 0.0);

	// specular shading
	vec3 reflectDir = reflect(lightDir, wNormal);
	float spec = pow(max(- dot(viewDir, reflectDir), 0.0), material.shininess);

	// attenuation
	float distance    = length(position - wPos);
	float attenuation = 1.0 / (constant + linear * distance + quadratic * (distance * distance));

	// combine results
	vec3 ambient  = 0.1 * material.ambient;
	vec3 diffuse  = 1.0 * diff * material.diffuse;
	vec3 specular = 0.5 * spec * material.specular;
	return (ambient + diffuse + specular) * attenuation * color;
}

vec3 additivePhongLighting(vec3 viewDir) {
	vec3 color = vec3(0.0);
	for(uint i = 0; i < nb_lights; i++)
		color += calcLight(i, viewDir);
	return color;
}