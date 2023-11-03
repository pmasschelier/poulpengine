#include "../../common/common.hpp"

#include <fstream>

#include <SceneManager.hpp>
#include <Shaders/ShaderBuilder.hpp>
#include <Skybox.hpp>
#include <Sphere.hpp>
#include <Plane.hpp>
#include <Model.hpp>

#include <ranges>

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

using namespace std::numbers;

extern bool wireframeMode;
extern bool captureInput;

void update(GLFWwindow* window) {
	commonKeyboardUpdate(window);
	keyboard.ack = true;
}

const static float kSizeSun = 1;
const static float kSizeEarth = 0.5;
const static float kSizeMoon = 0.25;
const static float kRadOrbitEarth = 10;
const static float kRadOrbitMoon = 2;

plp::ShaderBuilder builder;
plp::SceneManager scene;

#include <NameGenerator.hpp>

static void print_gen(plp::NameGenerator const& gen) {
	for(auto const& name: gen.getUsedNames())
		std::cout << name << ", ";
	std::cout << std::endl;
	std::cout << "Max floor suffix: " << gen.getMaxSuffix("floor") << std::endl;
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
	camera->setSpeed(8.f);
	camera->setRatio(WSIZE.x / WSIZE.y);
	camera->setPosition({ 0.f, 4.f, -10.f });
	camera->setTarget({ 0.f, 0.f, 0.f });
	camera->setFarClipping(300.f);

	bool success = scene.loadSkyboxFromFiles({
		"resources/skybox/right.png",
		"resources/skybox/left.png",
		"resources/skybox/top.png",
		"resources/skybox/bottom.png",
		"resources/skybox/front.png",
		"resources/skybox/back.png",
	});

	if(!success) {
		std::cerr << "Error while loading the Skybox." << std::endl;
		return EXIT_FAILURE;
	}

	if(!plp::ShaderBuilder::loadCommonModule("/common/light_casters.glsl", plp::LIGHT_CASTERS_GLSL_SOURCE));

	scene.addLight({
		.type = plp::LightManager::POINT,
	});

	auto sphere = std::make_shared<plp::RawModel>(plp::Sphere::createTexturedSphere(100, 100).create().value());

	auto sphere_vert = std::make_shared<plp::ShaderObject>(plp::ShaderBuilder::createShaderFromFile(
		plp::ShaderObject::VERTEX,
		"resources/shaders/sphere.vert"
	).value());

	////////////////////	SUN		////////////////////

	builder.addShader(sphere_vert);
	builder.addFile(plp::ShaderObject::FRAGMENT, "resources/shaders/sun.frag");
	auto sun_shader = scene.addShaderProgram("sun", builder.createProgram().value()).value();
	auto [sun, sunModel] = scene.createSceneNode("sun", sphere, sun_shader).value();
	sun->setScale(glm::vec3(kSizeSun));

	auto sun_tex = std::make_shared<plp::Texture2D>();
	sun_tex->loadFromFile("resources/textures/2k_sun.jpg");
	sunModel->addTexture(sun_tex, "sunTexture");

	////////////////////	EARTH		////////////////////

	builder.addShader(sphere_vert);
	builder.addFile(plp::ShaderObject::FRAGMENT, "resources/shaders/earth.frag");
	auto earth_shader = scene.addShaderProgram("earth", builder.createProgram().value()).value();
	earth_shader->setUniform("earthDistance", kRadOrbitEarth);
	earth_shader->setUniform("earthRadius", kSizeEarth);
	auto [earth, earthModel] = scene.createSceneNode("earth", sphere, earth_shader).value();
	earth->setScale(glm::vec3(kSizeEarth));

	auto earth_day = std::make_shared<plp::Texture2D>();
	earth_day->loadFromFile("resources/textures/2k_earth_daymap.jpg");
	earthModel->addTexture(earth_day, "dayTexture", 0);

	auto earth_night = std::make_shared<plp::Texture2D>();
	earth_night->loadFromFile("resources/textures/2k_earth_nightmap.jpg");
	earthModel->addTexture(earth_night, "nightTexture", 1);

	constexpr double earth_angle = glm::radians(23.5);
	glm::vec3 earth_rotation_axis(std::sin(earth_angle), std::cos(earth_angle), 0.f);
	earth->setRotation(glm::rotation(glm::vec3(0.0, 1.0, 0.0), earth_rotation_axis));

	////////////////////	MOON		////////////////////

	builder.addShader(sphere_vert);
	builder.addFile(plp::ShaderObject::FRAGMENT, "resources/shaders/moon.frag");
	auto moon_shader = scene.addShaderProgram("moon", builder.createProgram().value()).value();
	moon_shader->setUniform("moonRadius", kSizeMoon);
	auto [moon, moonModel] = scene.createSceneNode("moon", sphere, moon_shader).value();
	moon->setScale(glm::vec3(kSizeMoon));

	auto moon_tex = std::make_shared<plp::Texture2D>();
	moon_tex->loadFromFile("resources/textures/2k_moon.jpg");
	moonModel->addTexture(moon_tex);

	////////////////////	EARTH CENTER	////////////////////
	
	auto earthCenter = scene.createSceneNode("earthCenter").value();
	earthCenter->addChild(earth);
	earthCenter->addChild(moon);

	////////////////////	ASTEROID	////////////////////
	auto asteroid = scene.loadSceneFromFile("resources/models/rock/rock.obj").value();
	asteroid->setPosition(glm::vec3(0.f, 2.f, -5.f));

	// Setup Dear ImGui context
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();

	// Setup Platform/Renderer backends
	ImGui_ImplGlfw_InitForOpenGL(window, true);          // Second param install_callback=true will install GLFW callbacks and chain to existing ones.
	ImGui_ImplOpenGL3_Init();

	double currentTime = glfwGetTime();
	double lastTime = currentTime;

	double angle{}; // rotation angle of the earth

	while(!glfwWindowShouldClose(window)) {

		currentTime = glfwGetTime();
		elapsedTime = currentTime - lastTime;
		lastTime = currentTime;

		glfwPollEvents();
		update(window);

		double angle_disp = elapsedTime / 120.f * 2 * pi;
		angle += angle_disp;

		earthCenter->setPosition(glm::vec3(kRadOrbitEarth * std::cos(angle * 0.5), 0.f, kRadOrbitEarth * std::sin(angle * 0.5)));

		earth->rotate(glm::angleAxis((float)angle_disp, earth_rotation_axis));
		
		moon->setPosition(glm::vec3(kRadOrbitMoon * std::cos(angle * 2.f), 0.0, kRadOrbitMoon * std::sin(angle * 2.f)));
		moon->rotate(glm::angleAxis(- (float)angle_disp, glm::vec3(0.0, 1.0, 0.0)));

		moon_shader->setUniform("moonPos", moon->getPosition());

		plp::clear({ 0.2f, 0.3f, 0.3f, 1.0f });

		scene.render();

		/* ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData()); */

		glfwSwapBuffers(window);
	}

	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();
	
	return EXIT_SUCCESS;
}