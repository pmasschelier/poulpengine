#ifndef COMMAND_GLSL
#define COMMAND_GLSL

struct DrawArraysIndirectCommand {
	uint  count;
	uint  instanceCount;
	uint  first;
	uint  baseInstance;
};

struct DrawElementsIndirectCommand {
	uint  count;
    uint  instanceCount;
    uint  firstIndex;
    uint  baseVertex;
    uint  baseInstance;
};

#endif