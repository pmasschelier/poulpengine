#ifndef BOUNDINGBOX_GLSL
#define BOUNDINGBOX_GLSL

#include "/common/frustum.glsl"

struct AABB {
	vec3 center;
	vec3 extent;
};

AABB transform(AABB aabb, mat4 transform) {
	bounding_box globalAABB;
	globalAABB.center = transform * vec4(aabb.center, 1.0);

	vec3 left = transform[0] * aabb.extent.x;
	vec3 up = transform[1] * aabb.extent.x;
	vec3 forward = transform[2] * aabb.extent.x;
	
	vec3 newX = abs(dot(vec3(1.0, 0.0, 0.0), left)) 
	 + abs(dot(vec3(1.0, 0.0, 0.0), up))
	 + abs(dot(vec3(1.0, 0.0, 0.0), forward));
	vec3 newY = abs(dot(vec3(0.0, 1.0, 0.0), left)) 
	 + abs(dot(vec3(0.0, 1.0, 0.0), up))
	 + abs(dot(vec3(0.0, 1.0, 0.0), forward));
	vec3 newZ = abs(dot(vec3(0.0, 0.0, 1.0), left)) 
	 + abs(dot(vec3(0.0, 0.0, 1.0), up))
	 + abs(dot(vec3(0.0, 0.0, 1.0), forward));
	globalAABB.extent = vec3(newX, newY, newZ);
	return globalAABB;
}


float getSignedDistanceToPlane(vec4 plane, vec3 point) const
{
    return dot(vec3(plane), point) - plane.w;
}

bool isOnForwardPlane(vec4 plane, AABB aabb) {
	// Compute the projection interval radius of b onto L(t) = b.c + t * p.n
    const float r = 
		aabb.extents.x * abs(plane.x) +
		aabb.y * abs(plane.y) + 
		aabb.extents.z * abs(plane.z);

    return -r <= getSignedDistanceToPlane(plane, center);
}

bool isInFrustum(AABB aabb, Frustum frustum) {
	return isOnForwardPlane(frustum.leftFace, aabb)
	&& isOnForwardPlane(frustum.rightFace, aabb)
	&& isOnForwardPlane(frustum.upFace, aabb)
	&& isOnForwardPlane(frustum.bottomFace, aabb)
	&& isOnForwardPlane(frustum.nearFace, aabb)
	&& isOnForwardPlane(frustum.farFace, aabb); 
}

#endif