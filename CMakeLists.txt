cmake_minimum_required(VERSION 3.18)
include(CMakePrintHelpers)

project(
	PoulpEngine
	VERSION 1.0
	DESCRIPTION "A C++23 OpenGL4.6 graphic engine"
	LANGUAGES CXX)

# Set C++ standard to C++23
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_EXTENSIONS ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_COLOR_MAKEFILE ON)
option(CMAKE_EXPORT_COMPILE_COMMANDS OFF)
option(CMAKE_VERBOSE_MAKEFILE ON)

set(CMAKE_BUILD_TYPE Release CACHE STRING "Choose the type of build (Debug or Release)")
set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS Release Debug RelWithDebInfo MinSizeRel)

# Only do these if this is the main project, and not if it is included through add_subdirectory
if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)
	# Optionally set things like CMAKE_CXX_STANDARD, CMAKE_POSITION_INDEPENDENT_CODE here

	# Let's nicely support folders in IDEs
	set_property(GLOBAL PROPERTY USE_FOLDERS ON)

	# Testing only available if this is the main app
	# Note this needs to be done in the main CMakeLists
	# since it calls enable_testing, which must be in the
	# main CMakeLists.
	# include(CTest)

	# Docs only available if this is the main app
	find_package(Doxygen)
	# if(Doxygen_FOUND)
	# add_subdirectory(docs)
	# else()
	# message(STATUS "Doxygen not found, not building docs")
	# endif()
endif()

find_package(PkgConfig)
pkg_search_module(Assimp REQUIRED assimp)

# Find required packages
find_package(GLEW REQUIRED)
# find_package(Assimp REQUIRED)


set(FT_DISABLE_BROTLI OFF CACHE INTERNAL "" FORCE)
set(FT_DISABLE_BZIP2 OFF)
set(FT_DISABLE_HARFBUZZ OFF)
set(FT_DISABLE_PNG OFF)
set(FT_DISABLE_ZLIB OFF)
set(FT_ENABLE_ERROR_STRINGS OFF)
set(FT_REQUIRE_BROTLI OFF)
set(FT_REQUIRE_BZIP2 OFF)
set(FT_REQUIRE_HARFBUZZ OFF)
set(FT_REQUIRE_PNG OFF)
set(FT_REQUIRE_ZLIB OFF)

add_subdirectory(externals/freetype2)

# Add the include directories
include_directories(include externals/stb)
include_directories(include externals/freetype2/include)

# Add the source files for your library
file(GLOB_RECURSE LIBRARY_SOURCES src/*.cpp)
file(GLOB SHADER_DEPS shaders/*)

add_compile_options(-Wall -Wextra -Wpedantic -Wno-vla -march=native)
set_source_files_properties(src/SFML-based/ImageLoader.cpp PROPERTIES COMPILE_FLAGS -Wno-extra)

# Create a library from the source tut025-particle-system-tffiles
add_library(${PROJECT_NAME} ${LIBRARY_SOURCES})

set(SHADER_OUTPUT_SOURCEFILE ${CMAKE_CURRENT_SOURCE_DIR}/include/Shaders/ShaderSources.inl)
set(SHADER_SCRIPT ${CMAKE_CURRENT_SOURCE_DIR}/shaders/embed_shaders.sh)

add_custom_command(
	OUTPUT ${SHADER_OUTPUT_SOURCEFILE}
	PRE_BUILD
	COMMAND sh ${SHADER_SCRIPT} > ${SHADER_OUTPUT_SOURCEFILE}
	DEPENDS ${SHADER_DEPS} ${SHADER_SCRIPT}
	WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/shaders
)

add_custom_target(resources DEPENDS ${SHADER_OUTPUT_SOURCEFILE})
add_dependencies(${PROJECT_NAME} resources)

# Link the required libraries to your library
target_link_libraries(${PROJECT_NAME}
	PUBLIC GLEW::GLEW
	PUBLIC GL
	PRIVATE freetype
	PRIVATE assimp)

if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
	target_link_libraries(${PROJECT_NAME} PRIVATE stdc++exp)
endif()

# Conditional compilation of the example projects
option(BUILD_EXAMPLES "Build example projects" ON)
if(BUILD_EXAMPLES)
	add_subdirectory(examples)
endif()

set_target_properties(${PROJECT_NAME} PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR})
