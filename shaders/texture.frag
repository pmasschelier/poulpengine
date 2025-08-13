#version 460 core
#extension GL_ARB_shading_language_include : require

#include "/common/camera.glsl"
#include "/common/light_casters.glsl"

in VS_OUT {
	vec3 wPos;
    vec3 wNormal;
	vec2 texCoords;
};

#ifdef TEXTURE_DIFFUSE
uniform sampler2D t_diffuse;
#endif
#ifdef TEXTURE_SPECULAR
uniform sampler2D t_specular;
#endif
#ifdef TEXTURE_AMBIENT
uniform sampler2D t_ambient;
#endif
#ifdef TEXTURE_EMISSIVE
uniform sampler2D t_emissive;
#endif
#ifdef TEXTURE_HEIGHT
uniform sampler2D t_height;
#endif
#ifdef TEXTURE_NORMALS
uniform sampler2D t_normals;
#endif
#ifdef TEXTURE_SHININESS
uniform sampler2D t_shininess;
#endif
#ifdef TEXTURE_OPACITY
uniform sampler2D t_opacity;
#endif
#ifdef TEXTURE_DISPLACEMENT
uniform sampler2D t_displacement;
#endif

out vec4 FragColor;

void main() {
	vec3 viewDir = normalize(wPos - position);

	#ifdef TEXTURE_DIFFUSE
    vec3 diffuse = texture(t_diffuse, texCoords).xyz;
	#ifdef TEXTURE_AMBIENT
    vec3 ambient = texture(t_ambient, texCoords).xyz;
	#else
    vec3 ambient = diffuse;
	#endif
    #endif

	#ifdef TEXTURE_SPECULAR
    vec3 specular = texture(t_specular, texCoords).xyz;
	#else
    vec3 specular = vec3(0.0);
	#endif

	#ifdef TEXTURE_SHININESS
    float shininess = texture(t_shininess, texCoords).x;
	#else
    float shininess = 0.0;
	#endif

	#ifdef TEXTURE_DIFFUSE
    vec3 color = additivePhongLighting(viewDir, wPos, wNormal, Material(ambient, diffuse, specular, 0.0));
	#else
    vec3 color = additivePhongLighting(viewDir, wPos, wNormal);
	#endif
	FragColor = vec4(color, 1.0);
}