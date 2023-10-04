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
	mat4 projection; // 4 * 4 * 4 bytes = align 16
	mat4 view; // 4 * 4 * 4 bytes = align 16
	mat4 projectionView; // 4 * 4 * 4 bytes = align 16
	mat4 inversedTransposedView; // 4 * 4 * 4 bytes = align 12
	vec3 position; // 3 * 3 bytes = align 12
};

const float MAGNITUDE = 0.4;

void GenerateLine(int index)
{
	vec3 p1 = gs_in[index].wPos;
	vec3 p2 = p1 + gs_in[index].wNormal * MAGNITUDE;

	/* vec3 vNormal = normalize(vec3(vec4(mat3(inversedTransposedView) * gs_in[index].wNormal, 0.0)));
	vec4 n = projection * vec4(vNormal, 0.0) * MAGNITUDE; */

    gl_Position = projectionView * vec4(p1, 1.0);
    EmitVertex();

    gl_Position = projectionView * vec4(p2, 1.0);

    EmitVertex();
    EndPrimitive();
}

void main()
{
    GenerateLine(0); // first vertex normal
    GenerateLine(1); // second vertex normal
    GenerateLine(2); // third vertex normal
}  
