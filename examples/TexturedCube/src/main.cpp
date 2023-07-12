#include "../../common/common.hpp"

#include <Cube.hpp>
#include <Model.hpp>
#include <Skybox.hpp>

int main(void)
{
	constexpr glm::ivec2 WSIZE(800, 800);
	GLFWwindow* window = glfw_init("A Textured Cube", WSIZE);

	if(!window)
		return EXIT_FAILURE;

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