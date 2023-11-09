#ifndef LOCAL_TRANSFORM_GLSL
#define LOCAL_TRANSFORM_GLSL

struct SceneNode {
	uint parentIndex;
	mat4 model;
};

layout(std140, binding = 0) buffer LocalTransforms {
	SceneNode nodes[];
};

#endif