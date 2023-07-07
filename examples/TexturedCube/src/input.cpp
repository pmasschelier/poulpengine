
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <Camera.hpp>
#include <memory>

extern std::unique_ptr<plp::Camera> camera;
extern double elapsedTime;

void glfw_mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
	static bool firstMouse = true;
	static double lastX, lastY;
	static double lastTime;

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }
  
    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; 
    lastX = xpos;
    lastY = ypos;

    camera->moveView({ xoffset, yoffset }, elapsedTime);
}

void cameraPositionUpdate(GLFWwindow* window) {
	unsigned m{};
	if(glfwGetKey(window, GLFW_KEY_UP))
		m |= plp::Camera::FORWARD;
	if(glfwGetKey(window, GLFW_KEY_DOWN))
		m |= plp::Camera::BACKWARD;
	if(glfwGetKey(window, GLFW_KEY_RIGHT))
		m |= plp::Camera::RIGHT;
	if(glfwGetKey(window, GLFW_KEY_LEFT))
		m |= plp::Camera::LEFT;
	if(glfwGetKey(window, GLFW_KEY_SPACE))
		m |= plp::Camera::UP;
	if(glfwGetKey(window, GLFW_KEY_LEFT_SHIFT))
		m |= plp::Camera::DOWN;
	camera->move((plp::Camera::Movement) m, elapsedTime);
}