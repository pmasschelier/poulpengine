#include "../../common/common.hpp"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include <Model.hpp>
#include <ModelLoader.hpp>
#include <Plane.hpp>
#include <SceneManager.hpp>
#include <Shaders/ShaderBuilder.hpp>
#include <Skybox.hpp>
#include <TransformFeedbackParticleSystem.hpp>
#include <fstream>

extern bool wireframeMode;
extern bool captureInput;

void update(GLFWwindow *window)
{
	commonKeyboardUpdate(window);
	keyboard.ack = true;
}

int main(void)
{
	constexpr glm::ivec2 WSIZE(800, 800);
	GLFWwindow *window = glfw_init("Neighbourhood", WSIZE);
	glfwMaximizeWindow(window);

	if (!window)
		return EXIT_FAILURE;

	if (!plp::init())
		return EXIT_FAILURE;

	camera = std::make_unique<plp::Camera>();
	camera->setSpeed(30.f);
	camera->setRatio(WSIZE.x / WSIZE.y);
	camera->setPosition({0.f, 4.f, -10.f});
	camera->setTarget({0.f, 0.f, 0.f});
	camera->setFarClipping(1.f);
	camera->setFarClipping(100.f);

	plp::ShaderBuilder builder;
	plp::SceneManager scene;

	bool success = scene.loadSkyboxFromFiles({
		RESOURCE_PATH "resources/skyboxes/jajsnow1/right.jpg",
		RESOURCE_PATH "resources/skyboxes/jajsnow1/left.jpg",
		RESOURCE_PATH "resources/skyboxes/jajsnow1/top.jpg",
		RESOURCE_PATH "resources/skyboxes/jajsnow1/bottom.jpg",
		RESOURCE_PATH "resources/skyboxes/jajsnow1/front.jpg",
		RESOURCE_PATH "resources/skyboxes/jajsnow1/back.jpg",
	});

	if (!success)
	{
		std::cerr << "Error while loading the Skybox." << std::endl;
		return EXIT_FAILURE;
	}

	scene.addLight({
		.type = plp::Light::DIRECTIONAL,
		.constant = 2.f,
		.direction = glm::vec4(-1.f, -.7f, -0.5f, 0.f),
	});

	auto city = scene
					   .loadSceneFromFile(
						   RESOURCE_PATH
						   "resources/models/neighbourhood-city-modular-lowpoly/source/Untitled.glb"
					   )
					   .value();

	// Setup Dear ImGui context
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO &io = ImGui::GetIO();

	// Setup Platform/Renderer backends
	ImGui_ImplGlfw_InitForOpenGL(
		window, true
	); // Second param install_callback=true will install GLFW callbacks and chain to existing ones.
	ImGui_ImplOpenGL3_Init();

	double currentTime = glfwGetTime();
	double lastTime = currentTime;

	while (!glfwWindowShouldClose(window))
	{

		currentTime = glfwGetTime();
		elapsedTime = currentTime - lastTime;
		lastTime = currentTime;

		glfwPollEvents();
		update(window);

		plp::clear({0.2f, 0.3f, 0.3f, 1.0f});
		scene.render(*camera);

		/* ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData()); */

		glfwSwapBuffers(window);
	}

	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();

	return EXIT_SUCCESS;
}
