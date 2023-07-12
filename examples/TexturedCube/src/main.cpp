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
#include <Skybox.hpp>

std::unique_ptr<plp::Camera> camera;
double elapsedTime;

void glfw_error_callback([[maybe_unused]] int error, const char *description)
{
	std::cerr << "Error (GLFW) : " << description << std::endl;
}
void glfw_mouse_callback(GLFWwindow* window, double xpos, double ypos);
void cameraPositionUpdate(GLFWwindow* window);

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
	glfwWindowHint(GLFW_SAMPLES, 4);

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
	//glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glfwSetCursorPosCallback(window, glfw_mouse_callback);  

	if(!plp::init())
        return EXIT_FAILURE;
	
	camera = std::make_unique<plp::Camera>();
	camera->setRatio(WSIZE.x / WSIZE.y);
	camera->setPosition({ 0.f, 2.f, -5.f });
	camera->setTarget({ 0.f, 0.f, 0.f });

	plp::ShaderProgram::implementationLimits(std::cout);
	plp::ShaderObject::getVertexShaderTexture()->outputProperties(std::cout);
	plp::ShaderObject::getFragmentShaderTexture()->outputProperties(std::cout);

	auto shader = std::make_shared<plp::ShaderProgram>();
	shader->addShader(plp::ShaderObject::getVertexShaderTexture());
	shader->addShader(plp::ShaderObject::getFragmentShaderTexture());
	shader->load();
	shader->outputProperties(std::cout);
	shader->outputInterface(std::cout);

	auto craftingTex = std::make_shared<plp::Texture2D>();
	if(!craftingTex->loadFromFile("ressources/crafting_table.png")) {
		return EXIT_FAILURE;
	}

	auto cube = plp::Cube::createTexturedCube(3, 1, {0, 0, 2, 2, 1, 1});

	plp::Model cubeModel(cube, shader);
	cubeModel.addTexture(craftingTex);

	/*
	plp::Skybox skybox;

	skybox.loadFromFiles({
		"ressources/skybox/left.png",
		"ressources/skybox/right.png",
		"ressources/skybox/top.png",
		"ressources/skybox/bottom.png",
		"ressources/skybox/front.png",
		"ressources/skybox/back.png",
	});

	skybox.loadFromFiles({
		"ressources/skybox2/skybox_px.jpg",
		"ressources/skybox2/skybox_nx.jpg",
		"ressources/skybox2/skybox_py.jpg",
		"ressources/skybox2/skybox_ny.jpg",
		"ressources/skybox2/skybox_pz.jpg",
		"ressources/skybox2/skybox_nz.jpg",
	});*/

	double currentTime = glfwGetTime();
	double lastTime = currentTime;

	while(!glfwWindowShouldClose(window)) {

		currentTime = glfwGetTime();
		elapsedTime = currentTime - lastTime;
		lastTime = currentTime;

		cameraPositionUpdate(window);

		plp::clear({ 0.2f, 0.3f, 0.3f, 1.0f });

		cubeModel.render();
		// skybox.render();

		glfwSwapBuffers(window);
		glfwPollEvents();
	}
	
	return EXIT_SUCCESS;
}