#version 460 core
#extension GL_ARB_shading_language_include : require

layout (local_size_x = 64) in;

#include "/common/camera.glsl"
#include "/common/boundingbox.glsl"
#include "/common/global_transforms.glsl"
#include "/common/commands.glsl"

uniform vec3 aabbCenter;
uniform vec3 aabbExtent;

struct Model {
	vec4 center;
	vec4 extent;
	uint transformBase;
	DrawElementsIndirectCommand icommand;
};

layout(std140, binding = 2) restrict buffer Models {
	Model models[];
};

struct Instance {
	uint transformIndex;
	uint modelIndex;
	uint status;
};

layout(std140, binding = 1) readonly buffer Instances {
	Instance instances[];
}

layout(std140, binding = 3) writeonly buffer TransformedModels {
	GlobalTransform outputTransforms[];
}

void main()
{
	if(gl_GlobalInvocationID.x > instances.length())
		return;
	
	Instance x = instances[gl_GlobalInvocationID.x];
	GlobalTransform transform = nodes[x.transformIndex];
	Model model = models[x.modelIndex];
	AABB aabb;
	aabb.center = vec3(model.center);
	aabb.extent = vec3(model.extent);

	transformAABB(aabb, transform.model);
	if(!isInFrustum(aabb, frustum))
		return;
	
	uint size = atomicAdd(model.icommand.instanceCount, 1);
	outputTransforms[model.transformBase + size].model = transform.model;
	outputTransforms[model.transformBase + size].inversedTransposedModel = transform.inversedTransposedModel;
}
