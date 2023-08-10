cmake_minimum_required(VERSION 3.18)

project(
	PoulpEngine
	VERSION 1.0
	DESCRIPTION "A C++23 OpenGL4.6 graphic engine"
	LANGUAGES CXX)

# Set C++ standard to C++23
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Only do these if this is the main project, and not if it is included through add_subdirectory
if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)
	# Optionally set things like CMAKE_CXX_STANDARD, CMAKE_POSITION_INDEPENDENT_CODE here

	# Let's ensure -std=c++xx instead of -std=g++xx
	set(CMAKE_CXX_EXTENSIONS OFF)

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


# Find required packages
find_package(GLEW REQUIRED)

add_subdirectory(externals/freetype2)

# Add the include directories
include_directories(include externals/stb)
include_directories(include externals/freetype2/include)

add_compile_options(-Wall -Wextra -Wpedantic -Wno-vla)
set_source_files_properties(src/SFML-based/ImageLoader.cpp PROPERTIES COMPILE_FLAGS -Wno-extra)

# Add the source files for your library
file(GLOB LIBRARY_SOURCES src/*.cpp src/SFML-based/*.cpp)

# Create a library from the source files

add_library(${PROJECT_NAME} ${LIBRARY_SOURCES})

# Link the required libraries to your library
target_link_libraries(${PROJECT_NAME}
	PUBLIC GLEW::GLEW
	PUBLIC GL
	PRIVATE stdc++_libbacktrace
	PRIVATE freetype)

set_target_properties(${PROJECT_NAME} PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR})

# Conditional compilation of the example projects
option(BUILD_EXAMPLES "Build example projects" ON)
if(BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()