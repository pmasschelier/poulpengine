// To make sure there will be no header conflicts
// (should be fine even without that)
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <GL/glew.h>
#include <iostream>
#include <memory>

#include <PoulpEngine.hpp>
#include <Camera.hpp>
#include <Cube.hpp>
#include <Model.hpp>

std::unique_ptr<plp::Camera> camera;
double elapsedTime;

void glfw_error_callback([[gnu::unused]] int error, const char *description)
{
	std::cerr << "Error (GLFW) : " << description << std::endl;
}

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

int main(void)
{
	const char *vs = glfwGetVersionString();
	std::cout << "GLFW version : " << vs << std::endl;
	glfwSetErrorCallback(glfw_error_callback);

	if (!glfwInit())
	{
		std::cerr << "Initialization of GLFW failed" << std::endl;
		return EXIT_FAILURE;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, true);

	constexpr glm::ivec2 WSIZE(800, 800);
	GLFWwindow* window = glfwCreateWindow(WSIZE.x, WSIZE.y, "A Textured Cube", nullptr, nullptr);
	
	if (!window)
	{
		// Window or OpenGL context creation failed
		std::cerr << "Window or OpenGL context creation failed" << std::endl;
		return EXIT_FAILURE;
	}

	glfwMakeContextCurrent(window);
	glfwSetInputMode(window, GLFW_STICKY_KEYS, GLFW_TRUE);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glfwSetCursorPosCallback(window, glfw_mouse_callback);  

	if(!plp::init())
        return EXIT_FAILURE;
	
	camera = std::make_unique<plp::Camera>();
	camera->setRatio(WSIZE.x / WSIZE.y);
	camera->setPosition({ 0.f, 2.f, -5.f });
	camera->setTarget({ 0.f, 0.f, 0.f });

	auto cube = plp::Cube::createColoredCube();
	auto shader = std::make_shared<plp::Shader>();
	shader->addFile("ressources/shader.vert", GL_VERTEX_SHADER);
	shader->addFile("ressources/shader.frag", GL_FRAGMENT_SHADER);
	shader->load();
	plp::Model cubeModel(cube, shader);

	double currentTime = glfwGetTime();
	double lastTime = currentTime;

	while(!glfwWindowShouldClose(window)) {

		currentTime = glfwGetTime();
		elapsedTime = currentTime - lastTime;
		lastTime = currentTime;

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

		plp::clear({ 0.2f, 0.3f, 0.3f, 1.0f });

		cubeModel.render();

		glfwSwapBuffers(window);
		glfwPollEvents();
	}
	
	return EXIT_SUCCESS;
}