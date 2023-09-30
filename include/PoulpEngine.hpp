#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>

#include "SFML-based/Image.hpp"

namespace plp {

bool init();

void clear(glm::vec4 color);

void setViewPort(glm::uvec4 const& viewport);

void setWireframeMode(bool activate = true);

bool screenshot(glm::uvec2 wsize, Image& screen);

void loadFileFromDisk(std::filesystem::path const& path, std::string const& virtual_filename, GLenum type = GL_SHADER_INCLUDE_ARB);

}
