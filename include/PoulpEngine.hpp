#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>

namespace plp {

bool init();

void clear(glm::vec4 color);

void setViewPort(glm::uvec4 const& viewport);

void setWireframeMode(bool activate = true);

}
