set(SHADER_DEPS
    boundingbox.glsl
    camera.glsl
    colors.frag
    colors.vert
    color_texture.frag
    culling.geom
    culling.vert
    fog.glsl
    frustum.glsl
    global_transforms.glsl
    light_casters.glsl
    local_transforms.glsl
    materials.frag
    normals.geom
    passthrough.vert
    position.vert
    random.glsl
    sprite2D.vert
    texture.frag
    texture_instanced.vert
    texture.vert
    unicolor.frag
)
set(SHADER_OUTPUT_SOURCEFILE ${CMAKE_CURRENT_BINARY_DIR}/ShaderSources.inl)
set(SHADER_SCRIPT embed_shaders.py)

add_custom_command(
	OUTPUT ${SHADER_OUTPUT_SOURCEFILE}
	PRE_BUILD
    COMMAND python ${SHADER_SCRIPT} ${SHADER_DEPS} > ${SHADER_OUTPUT_SOURCEFILE}
	DEPENDS ${SHADER_DEPS} ${SHADER_SCRIPT} 
	WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)

add_custom_target(shaders DEPENDS ${SHADER_OUTPUT_SOURCEFILE})

