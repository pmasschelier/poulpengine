#include "../../common/common.hpp"

#include <Skybox.hpp>
#include <Teapot.hpp>
#include <Model.hpp>
#include <LightManager.hpp>

#include <ranges>

int main(void)
{
	constexpr glm::ivec2 WSIZE(800, 800);
	GLFWwindow* window = glfw_init("Skybox reflection", WSIZE);

	if(!window)
		return EXIT_FAILURE;

	if(!plp::init())
        return EXIT_FAILURE;
	
	camera = std::make_unique<plp::Camera>();
	camera->setRatio(WSIZE.x / WSIZE.y);
	camera->setPosition({ 0.f, 2.f, -5.f });
	camera->setTarget({ 0.f, 0.f, 0.f });

	plp::Skybox skybox;

	skybox.loadFromFiles({
		"ressources/skybox/skybox_px.jpg",
		"ressources/skybox/skybox_nx.jpg",
		"ressources/skybox/skybox_py.jpg",
		"ressources/skybox/skybox_ny.jpg",
		"ressources/skybox/skybox_pz.jpg",
		"ressources/skybox/skybox_nz.jpg",
	});

	auto rawteapot = std::make_shared<plp::RawModel>(plp::createTeapot());

	auto shader = std::make_shared<plp::ShaderProgram>();
	shader->addShader(plp::ShaderObject::getVertexShaderPassthrough());
	shader->addFile("ressources/shaders/teapot.cs", GL_TESS_CONTROL_SHADER);
	shader->addFile("ressources/shaders/teapot.es", GL_TESS_EVALUATION_SHADER);
	// shader->addFile("ressources/shaders/teapot.geom", GL_GEOMETRY_SHADER);
	shader->addFile("ressources/shaders/teapot.frag", GL_FRAGMENT_SHADER);

	if(!shader->load()) {
		shader->outputInfoLog(std::cerr);
		return EXIT_FAILURE;
	}

	plp::LightManager lightman;
	lightman.addDirectionalLight({ 0.f, -2.f, 5.f }, { 1.0, 0.0, 0.0 });

	plp::Model teapotModel(rawteapot, shader);

	double currentTime = glfwGetTime();
	double lastTime = currentTime;

	while(!glfwWindowShouldClose(window)) {

		currentTime = glfwGetTime();
		elapsedTime = currentTime - lastTime;
		lastTime = currentTime;

		cameraPositionUpdate(window);

		plp::clear({ 0.2f, 0.3f, 0.3f, 1.0f });

		// glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
		teapotModel.render();
		// glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
		skybox.render();

		glfwSwapBuffers(window);
		glfwPollEvents();
	}
	
	return EXIT_SUCCESS;
}