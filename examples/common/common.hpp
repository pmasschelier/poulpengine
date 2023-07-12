#ifndef COMMON_HPP
#define COMMON_HPP

// To make sure there will be no header conflicts
// (should be fine even without that)
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <GL/glew.h>

#include <iostream>
#include <memory>

#include <PoulpEngine.hpp>
#include <Camera.hpp>

extern std::unique_ptr<plp::Camera> camera;
extern double elapsedTime;

GLFWwindow* glfw_init(std::string_view const& title, glm::ivec2 wsize);
void cameraPositionUpdate(GLFWwindow* window);

#endif