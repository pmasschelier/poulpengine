#ifndef TEAPOT_HPP
#define TEAPOT_HPP

#include <algorithm>
#include <array>
#include <iostream>
#include <ranges>
#include <vector>

#include <glm/vec3.hpp>

#include "RawModel.hpp"

namespace plp {

consteval std::array<glm::vec3, 32 * 16> teapotPatches();

RawModel createTeapot();

#include "Teapot.inl"

}

#endif