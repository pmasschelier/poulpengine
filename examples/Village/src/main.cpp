#include "../../common/common.hpp"

#include <fstream>

#include <Skybox.hpp>
#include <SimpleParticleSystem.hpp>
#include <Plane.hpp>
#include <ModelLoader.hpp>
#include <Shaders/ShaderBuilder.hpp>

#include <ranges>

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

extern bool wireframeMode;
extern bool captureInput;

void update(GLFWwindow* window) {
	commonKeyboardUpdate(window);
	keyboard.ack = true;
}

plp::ShaderBuilder builder;

plp::Model createFloor() {
	builder.addShader(plp::ShaderObject::getShader(plp::VERTEX_TEXTURE_SOURCE));
	builder.addFile(plp::ShaderObject::FRAGMENT, "resources/shaders/floor.frag");
	auto program = builder.createProgram();

	plp::Model floor(plp::Plane::getTexturedPlane(), program.value());
	
	auto snow_tex = std::make_shared<plp::Texture2D>();
	if(!snow_tex->loadFromFile("resources/textures/snow.png"))
		throw new std::runtime_error("snow.png couldn't be loaded.");
	snow_tex->setRepeated(true);
	snow_tex->generateMipmap();
	
	auto pavement_tex = std::make_shared<plp::Texture2D>();
	if(!pavement_tex->loadFromFile("resources/textures/pavement.jpg"))
		throw new std::runtime_error("pavement.png couldn't be loaded.");
	pavement_tex->setRepeated(true);
	pavement_tex->generateMipmap();
	
	auto path_tex = std::make_shared<plp::Texture2D>();
	if(!path_tex->loadFromFile("resources/textures/path.png"))
		throw new std::runtime_error("path.png couldn't be loaded.");
	path_tex->setSmooth(true);

	floor.addTexture(snow_tex, "snow", 0);
	floor.addTexture(pavement_tex, "pavement", 1);
	floor.addTexture(path_tex, "path", 2);

	floor.setScale({ 200.0, 1.0, 200.0 });

	return floor;
}

int main(void)
{
	constexpr glm::ivec2 WSIZE(800, 800);
	GLFWwindow* window = glfw_init("Teapot and skybox", WSIZE);
	glfwMaximizeWindow(window);

	if(!window)
		return EXIT_FAILURE;

	if(!plp::init())
        return EXIT_FAILURE;
	
	camera = std::make_unique<plp::Camera>();
	camera->setSpeed(30.f);
	camera->setRatio(WSIZE.x / WSIZE.y);
	camera->setPosition({ 0.f, 4.f, -10.f });
	camera->setTarget({ 0.f, 0.f, 0.f });
	camera->setFarClipping(300.f);
	

	plp::Skybox skybox;

	skybox.loadFromFiles({
		"resources/skyboxes/jajsnow1/right.jpg",
		"resources/skyboxes/jajsnow1/left.jpg",
		"resources/skyboxes/jajsnow1/top.jpg",
		"resources/skyboxes/jajsnow1/bottom.jpg",
		"resources/skyboxes/jajsnow1/front.jpg",
		"resources/skyboxes/jajsnow1/back.jpg",
	});

	plp::Model floor = createFloor();

	plp::FireParticleSystem system(1000);
	system.initialize();
	system.setGeneratedAmount(40, 0.01f);
	system.setParticlesColor(glm::vec3(0.83f, 0.435f, 0.0f));
	system.setGeneratedPositionMinMax(glm::vec3(50.0f, 0.0f, 16.0f), glm::vec3(54.0f, 0.0f, 20.0f));
	system.setGeneratedVelocityMinMax(glm::vec3(-2.5f, 0.0f, -2.5f), glm::vec3(2.5f, 8.0f, 2.5f));
	system.setGeneratedLifetimeMinMax(1.5f, 4.0f);
	system.setGeneratedSizeMinMax(0.2f, 0.7f);

	plp::ModelLoader loader;
	auto scheune = loader.loadFromFile("resources/models/scheune_3ds/scheune.3ds");

	// Setup Dear ImGui context
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();

	// Setup Platform/Renderer backends
	ImGui_ImplGlfw_InitForOpenGL(window, true);          // Second param install_callback=true will install GLFW callbacks and chain to existing ones.
	ImGui_ImplOpenGL3_Init();

	double currentTime = glfwGetTime();
	double lastTime = currentTime;

	while(!glfwWindowShouldClose(window)) {

		currentTime = glfwGetTime();
		elapsedTime = currentTime - lastTime;
		lastTime = currentTime;

		glfwPollEvents();
		update(window);

		system.updateParticles(elapsedTime);

		plp::clear({ 0.2f, 0.3f, 0.3f, 1.0f });
		
		floor.render();
		skybox.render();
		system.renderParticles(*camera);

		/* ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData()); */

		glfwSwapBuffers(window);
	}

	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();
	
	return EXIT_SUCCESS;
}