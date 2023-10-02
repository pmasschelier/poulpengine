// tessellation control shader
#version 460

// specify number of control points per patch output
// this value controls the size of the input and output arrays
layout (vertices = 16) out;

in gl_PerVertex
{
	vec4 gl_Position;
	float gl_PointSize;
	float gl_ClipDistance[];
} gl_in[gl_MaxPatchVertices];

out gl_PerVertex
{
	vec4 gl_Position;
	float gl_PointSize;
	float gl_ClipDistance[];
} gl_out[];

layout (std140) uniform Camera
{
	mat4 projection; // 4 * 4 * 4 bytes = align 16
	mat4 view; // 4 * 4 * 4 bytes = align 16
	mat4 projectionView; // 4 * 4 * 4 bytes = align 16
	mat4 inversedTransposedView; // 4 * 4 * 4 bytes = align 12
	vec3 position; // 3 * 3 bytes = align 12
};

void main()
{
    // ----------------------------------------------------------------------
    // pass attributes through
    gl_out[gl_InvocationID].gl_Position = gl_in[gl_InvocationID].gl_Position;

    // ----------------------------------------------------------------------
    // invocation zero controls tessellation levels for the entire patch
    if (gl_InvocationID == 0)
    {
		// Step 1: define constants to control tessellation parameters
		// set these as desired for your world scale
		const int MIN_TESS_LEVEL = 4;
		const int MAX_TESS_LEVEL = 16;
		const float MIN_DISTANCE = 2;
		const float MAX_DISTANCE = 20;

		// ----------------------------------------------------------------------
		// Step 2: transform each vertex into eye space
		vec4 eyeSpacePos00 = view * gl_in[0].gl_Position;
		vec4 eyeSpacePos01 = view * gl_in[3].gl_Position;
		vec4 eyeSpacePos10 = view * gl_in[12].gl_Position;
		vec4 eyeSpacePos11 = view * gl_in[15].gl_Position;

		// ----------------------------------------------------------------------
		// Step 3: "distance" from camera scaled between 0 and 1
		float distance00 = clamp((abs(eyeSpacePos00.z)-MIN_DISTANCE) / (MAX_DISTANCE-MIN_DISTANCE), 0.0, 1.0);
		float distance01 = clamp((abs(eyeSpacePos01.z)-MIN_DISTANCE) / (MAX_DISTANCE-MIN_DISTANCE), 0.0, 1.0);
		float distance10 = clamp((abs(eyeSpacePos10.z)-MIN_DISTANCE) / (MAX_DISTANCE-MIN_DISTANCE), 0.0, 1.0);
		float distance11 = clamp((abs(eyeSpacePos11.z)-MIN_DISTANCE) / (MAX_DISTANCE-MIN_DISTANCE), 0.0, 1.0);

		// ----------------------------------------------------------------------
		// Step 4: interpolate edge tessellation level based on closer vertex
		float tessLevel0 = mix( MAX_TESS_LEVEL, MIN_TESS_LEVEL, min(distance10, distance00) );
		float tessLevel1 = mix( MAX_TESS_LEVEL, MIN_TESS_LEVEL, min(distance00, distance01) );
		float tessLevel2 = mix( MAX_TESS_LEVEL, MIN_TESS_LEVEL, min(distance01, distance11) );
		float tessLevel3 = mix( MAX_TESS_LEVEL, MIN_TESS_LEVEL, min(distance11, distance10) );

		// ----------------------------------------------------------------------
		// Step 5: set the corresponding outer edge tessellation levels
		gl_TessLevelOuter[0] = tessLevel0;
		gl_TessLevelOuter[1] = tessLevel1;
		gl_TessLevelOuter[2] = tessLevel2;
		gl_TessLevelOuter[3] = tessLevel3;

		// ----------------------------------------------------------------------
		// Step 6: set the inner tessellation levels to the max of the two parallel edges
		gl_TessLevelInner[0] = max(tessLevel1, tessLevel3);
		gl_TessLevelInner[1] = max(tessLevel0, tessLevel2);
    }
}
	