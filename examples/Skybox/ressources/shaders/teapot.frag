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
		lightDir = normalize(light.position - wPos);
	else if(light.type == 1)
		lightDir = light.direction;
	
	// diffuse shading
	float diff = max(- dot(wNormal, lightDir), 0.0);

	// specular shading
	vec3 reflectDir = reflect(lightDir, wNormal);
	float spec = pow(max(- dot(viewDir, reflectDir), 0.0), 32);// material.shininess);

	// attenuation
	/*float distance    = length(light.position - wPos);
	float attenuation = 1.0 / (light.constant + light.linear * distance + 
					light.quadratic * (distance * distance)); */
	// combine results

	vec3 ambient  = 0.1 * material.ambient;
	vec3 diffuse  = 1.0 * diff * material.diffuse;
	vec3 specular = 0.5 * spec * material.specular;

	/*ambient  *= attenuation;
	diffuse  *= attenuation;
	specular *= attenuation;*/
	return (ambient + diffuse + specular) * light.color;
} 


void main()
{
    /*float ambientStrength = 0.1;
    float ambient = ambientStrength;

	float diff = max(- dot(wNormal, lights[0].direction), 0.0);
	float diffuse = diff;

	vec3 viewDir = normalize(position - wPos);
	vec3 reflectDir = reflect(-lights[0].direction, wNormal);

	float spec = pow(max(-dot(viewDir, reflectDir), 0.0), 32);
	float specularStrength = 0.5;
	float specular = specularStrength * spec; 

	float intensity = ambient + diffuse + specular;*/
	vec3 color = CalcLight(lights[0], normalize(wPos - position));
	FragColor = vec4(color, 1.0);
}