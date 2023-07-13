
#include "common.hpp"


std::unique_ptr<plp::Camera> camera;
double elapsedTime;

void glfw_error_callback(int error, const char *description);
void glfw_mouse_callback(GLFWwindow* window, double xpos, double ypos);
void glfw_framebuffer_size_callback(GLFWwindow* window, int width, int height);

GLFWwindow* glfw_init(std::string_view const& title, glm::ivec2 wsize) {
	const char *vs = glfwGetVersionString();
	std::cout << "GLFW version : " << vs << std::endl;
	glfwSetErrorCallback(glfw_error_callback);

	if (!glfwInit())
	{
		std::cerr << "Initialization of GLFW failed" << std::endl;
		return nullptr;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, true);
	glfwWindowHint(GLFW_SAMPLES, 4);

	GLFWwindow* window = glfwCreateWindow(wsize.x, wsize.y, title.data(), nullptr, nullptr);
	
	if (!window)
	{
		// Window or OpenGL context creation failed
		std::cerr << "Window or OpenGL context creation failed" << std::endl;
		return nullptr;
	}

	glfwMakeContextCurrent(window);
	glfwSetInputMode(window, GLFW_STICKY_KEYS, GLFW_TRUE);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glfwSetCursorPosCallback(window, glfw_mouse_callback); 
	glfwSetFramebufferSizeCallback(window, glfw_framebuffer_size_callback);

	return window;
}

void glfw_error_callback([[maybe_unused]] int error, const char *description)
{
	std::cerr << "Error (GLFW) : " << description << std::endl;
}

void glfw_mouse_callback([[maybe_unused]]GLFWwindow* window, double xpos, double ypos)
{
	static bool firstMouse = true;
	static double lastX, lastY;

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

void glfw_framebuffer_size_callback([[maybe_unused]] GLFWwindow* window, int width, int height)
{
    plp::setViewPort({0, 0, width, height});
	camera->setRatio((float) width/height);
}

void cameraPositionUpdate(GLFWwindow* window) {
	static bool wireframe = false;
	static bool w_pressed = false;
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
	
	if(glfwGetKey(window, GLFW_KEY_W) || glfwGetKey(window, GLFW_KEY_Z)) {
		if(!w_pressed) {
			w_pressed = true;
			wireframe = !wireframe;
			plp::setWireframeMode(wireframe);
			plp::Image screenshot;
			int width, height;
			glfwGetWindowSize(window, &width, &height);
			plp::screenshot(glm::uvec2(width, height), screenshot);
			if(!screenshot.saveToFile("screenshot.png"))
				std::cerr << "Le screenshot n'a pas pu être sauvegardé en tant que screenshot.png" << std::endl;
		}
	}
	else {
		w_pressed = false;
	}

	camera->move((plp::Camera::Movement) m, elapsedTime);
}