examples = [
  '01 - Textured Cube',
  '02 - Skybox',
  '03 - Village',
  '04 - Solar System',
  '05 - Neighbourhood'
]

glfw_dep = dependency('glfw3')
imgui_dep = dependency('imgui')
common_dep = declare_dependency(
  sources: 'common/common.cpp',
  include_directories: 'common'
)

fs = import('fs')
resources = []
foreach dir : examples
  subdir(dir)
  executable(target, [src],
    dependencies: [common_dep, pl_dep, glew_dep, glfw_dep, imgui_dep],
    cpp_args: ['-DRESOURCE_PATH="' + meson.current_source_dir() / dir / '"'],
    install: true
  )
endforeach
