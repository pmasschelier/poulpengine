// tessellation evaluation shader
#version 460

layout (quads, fractional_odd_spacing, ccw) in;

layout (std140) uniform Camera
{
	mat4 projection;
	mat4 view;
	mat4 projectionView;
	vec3 position;
};

void main()
{
    // get patch coordinate
    float u = gl_TessCoord.x;
    float v = gl_TessCoord.y;


	const float Bv[4] = {(1-v)*(1-v)*(1-v), 3*v*(1-v)*(1-v), 3*v*v*(1-v), v*v*v};
	const float Bu[4] = {(1-u)*(1-u)*(1-u), 3*u*(1-u)*(1-u), 3*u*u*(1-u), u*u*u};
	vec4 p = 
		Bu[0] * (
		Bv[0] * gl_in[0].gl_Position
	+	Bv[1] * gl_in[1].gl_Position
	+	Bv[2] * gl_in[2].gl_Position
	+	Bv[3] * gl_in[3].gl_Position)
	+	Bu[1] * (
		Bv[0] * gl_in[4].gl_Position
	+	Bv[1] * gl_in[5].gl_Position
	+	Bv[2] * gl_in[6].gl_Position
	+	Bv[3] * gl_in[7].gl_Position)
	+	Bu[2] * (
		Bv[0] * gl_in[8].gl_Position
	+	Bv[1] * gl_in[9].gl_Position
	+	Bv[2] * gl_in[10].gl_Position
	+	Bv[3] * gl_in[11].gl_Position)
	+	Bu[3] * (
	+	Bv[0] * gl_in[12].gl_Position
	+	Bv[1] * gl_in[13].gl_Position
	+	Bv[2] * gl_in[14].gl_Position
	+	Bv[3] * gl_in[15].gl_Position);

    // ----------------------------------------------------------------------
    // output patch point position in clip space
    gl_Position = projectionView * p;
}