#version 460 core
#extension GL_ARB_shading_language_include : require

#include "/common/camera.glsl"
#include "/common/boundingbox.glsl"

uniform vec3 aabbCenter;
uniform vec3 aabbExtent;

layout (location = 8) in mat4 model;
layout (location = 13) in mat3 inversedTransposedModel;

out bool shouldRender;
out mat4 outModel;
out mat3 outInversedTransposedModel;

void main() {
	AABB aabb;
	aabb.center = aabbCenter;
	aabb.extent = aabbExtent;
	AABB globalAABB = transform(aabb, model);
	shouldRender = isInFrustum(aabb, frustum);
	outModel = model;
	outInversedTransposedModel = inversedTransposedModel;
}
