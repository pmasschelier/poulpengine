shaders = files(
  'boundingbox.glsl',
  'camera.glsl',
  'colors.frag',
  'colors.vert',
  'color_texture.frag',
  'culling.geom',
  'culling.vert',
  'fog.glsl',
  'frustum.glsl',
  'global_transforms.glsl',
  'light_casters.glsl',
  'local_transforms.glsl',
  'materials.frag',
  'normals.geom',
  'passthrough.vert',
  'position.vert',
  'random.glsl',
  'sprite2D.vert',
  'texture.frag',
  'texture_instanced.vert',
  'texture.vert',
  'unicolor.frag'
)

script = find_program('embed_shaders.py')

shaders = custom_target('embed-shaders',
  input: shaders,
  output: 'ShaderSources.inl',
  command: [script, '@INPUT@'],
  capture: true
)
