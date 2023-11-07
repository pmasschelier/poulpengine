layout(points) in;
layout(points, max_vertices = 1) out;

in bool shouldRender[1];
in mat4 model[1];
in mat3 inversedTransposedModel[1];
 
out mat4 outModel;
out mat3 outInversedTransposedModel;
 
void main() {
    /* only emit primitive if the object is visible */
    if (shouldRender[0])
    {
        outModel = model[0];
		outInversedTransposedModel = inversedTransposedModel[0];
        EmitVertex();
        EndPrimitive();
    }
}