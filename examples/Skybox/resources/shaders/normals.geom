#version 460
layout (triangles) in;
layout (line_strip, max_vertices = 6) out;

in gl_PerVertex
{
	vec4 gl_Position;
	float gl_PointSize;
	float gl_ClipDistance[];
} gl_in[];

out gl_PerVertex
{
	vec4 gl_Position;
	float gl_PointSize;
	float gl_ClipDistance[];
};

in VS_OUT {
	vec3 wPos;
    vec3 wNormal;
} gs_in[];

layout (std140) uniform Camera
{
	mat4 projection;
	mat4 view;
	mat4 projectionView;
	vec3 position;
};

const float MAGNITUDE = 0.4;

void GenerateLine(int index)
{	
	const mat3 normalMatrix = mat3(transpose(inverse(view)));

	vec4 p = gl_in[index].gl_Position;

	vec3 vNormal = normalize(vec3(vec4(normalMatrix * gs_in[index].wNormal, 0.0)));
	vec4 n = projection * vec4(vNormal, 0.0) * MAGNITUDE;

    gl_Position = p;
    EmitVertex();

    gl_Position = p + n;

    EmitVertex();
    EndPrimitive();
}

void main()
{
    GenerateLine(0); // first vertex normal
    GenerateLine(1); // second vertex normal
    GenerateLine(2); // third vertex normal
}  
