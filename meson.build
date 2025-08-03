project('PoulpEngine', 'cpp',
  version: '0.1',
  meson_version: '>=1.3.0',
  license: 'MIT',
  license_files: 'LICENSE',
  default_options: [
    'warning_level=3',
    'default_library=both',
    'cpp_std=gnu++23'
  ]
)

cpp = meson.get_compiler('cpp')

cmake = import('cmake')
assimp_opts = cmake.subproject_options()
assimp_opts.add_cmake_defines({
  'BUILD_SHARED_LIBS': 'OFF',
  'ASSIMP_INSTALL': 'OFF',
  'ASSIMP_INSTALL_PDB': 'OFF',
  'ASSIMP_BUILD_ASSIMP_VIEW': 'OFF',
})
assimp_subproject = cmake.subproject('assimp', options: assimp_opts)
assimp_dep = assimp_subproject.dependency('assimp')

freetype_dep = dependency('freetype2')
glew_dep = dependency('glew')

deps = [assimp_dep, freetype_dep, glew_dep]

libbacktrace = cpp.find_library('stdc++exp', required: true)
if libbacktrace.found()
  deps += libbacktrace
endif

subdir('src')
subdir('shaders')

lib = library(
  'poulpengine',
  src,
  include_directories: ['include', 'externals/stb'],
  dependencies: deps,
  sources: shaders,
  install: true
)

pl_dep = declare_dependency(
  link_with: [lib],
  include_directories: ['include']
)

subdir('examples')
