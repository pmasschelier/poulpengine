#include "../../common/common.hpp"

#include <fstream>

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
		"resources/skybox/right.png",
		"resources/skybox/left.png",
		"resources/skybox/bottom.png",
		"resources/skybox/top.png",
		"resources/skybox/front.png",
		"resources/skybox/back.png",
	});

	auto sphere = plp::Sphere::createTexturedSphere(100, 100);

	auto earth_shader = std::make_shared<plp::ShaderProgram>();
	auto moon_shader = std::make_shared<plp::ShaderProgram>();
	auto sun_shader = std::make_shared<plp::ShaderProgram>();;

	auto sphere_vert = std::make_shared<plp::ShaderObject>(GL_VERTEX_SHADER);
	if(!sphere_vert->loadFromFile("resources/shaders/sphere.vert"))
		std::cerr << "Erreur lors du chargement de sphere.vert" << std::endl;

	earth_shader->addShader(sphere_vert);
	moon_shader->addShader(sphere_vert);
	sun_shader->addShader(sphere_vert);

	////////////////////	SUN		////////////////////

	sun_shader->addFile("resources/shaders/sun.frag", GL_FRAGMENT_SHADER);
	sun_shader->load();
	plp::Model sun(sphere, sun_shader);
	sun.setScale(glm::vec3(kSizeSun));

	auto sun_tex = std::make_shared<plp::Texture2D>();
	sun_tex->loadFromFile("resources/textures/2k_sun.jpg");
	sun.addTexture(sun_tex, "sunTexture");

	////////////////////	EARTH		////////////////////

	earth_shader->addFile("resources/shaders/earth.frag", GL_FRAGMENT_SHADER);
	earth_shader->load();
	earth_shader->setUniform("earthDistance", kRadOrbitEarth);
	earth_shader->setUniform("earthRadius", kSizeEarth);
	plp::Model earth(sphere, earth_shader);
	earth.setScale(glm::vec3(kSizeEarth));

	auto earth_day = std::make_shared<plp::Texture2D>();
	earth_day->loadFromFile("resources/textures/2k_earth_daymap.jpg");
	earth.addTexture(earth_day, "dayTexture", 0);

	auto earth_night = std::make_shared<plp::Texture2D>();
	earth_night->loadFromFile("resources/textures/2k_earth_nightmap.jpg");
	earth.addTexture(earth_night, "nightTexture", 1);

	constexpr auto earth_angle = 23.5 / 180.0 * pi;
	glm::vec3 earth_rotation_axis(std::sin(earth_angle), std::cos(earth_angle), 0.f);
	earth.setRotation(glm::rotation(glm::vec3(0.0, 1.0, 0.0), earth_rotation_axis));

	////////////////////	MOON		////////////////////

	moon_shader->addFile("resources/shaders/moon.frag", GL_FRAGMENT_SHADER);
	moon_shader->load();
	moon_shader->setUniform("moonRadius", kSizeMoon);
	plp::Model moon(sphere, moon_shader);
	moon.setScale(glm::vec3(kSizeMoon));

	auto moon_tex = std::make_shared<plp::Texture2D>();
	moon_tex->loadFromFile("resources/textures/2k_moon.jpg");
	moon.addTexture(moon_tex);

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

/* 
	earth.setPosition(glm::vec3(kRadOrbitEarth * std::cos(angle * 0.5), 0.f, kRadOrbitEarth * std::sin(angle * 0.5)));

	auto moonPosRel = glm::vec3(kRadOrbitMoon * std::cos(angle * 2.f), 0.0, kRadOrbitMoon * std::sin(angle * 2.f));
	moon.setPosition(earth.getPosition() + moonPosRel); */

	while(!glfwWindowShouldClose(window)) {

		currentTime = glfwGetTime();
		elapsedTime = currentTime - lastTime;
		lastTime = currentTime;

		glfwPollEvents();
		update(window);

		double angle_disp = elapsedTime / 120.f * 2 * pi;
		angle += angle_disp;
		earth.setPosition(glm::vec3(kRadOrbitEarth * std::cos(angle * 0.5), 0.f, kRadOrbitEarth * std::sin(angle * 0.5)));
		earth.rotate(glm::angleAxis((float)angle_disp, earth_rotation_axis));

		auto moonPosRel = glm::vec3(kRadOrbitMoon * std::cos(angle * 2.f), 0.0, kRadOrbitMoon * std::sin(angle * 2.f));
		moon.setPosition(earth.getPosition() + moonPosRel);
		moon.rotate(glm::angleAxis(- (float)angle_disp, glm::vec3(0.0, 1.0, 0.0)));

		moon_shader->setUniform("moonPos", moon.getPosition());

		plp::clear({ 0.2f, 0.3f, 0.3f, 1.0f });

		sun.render();
		earth.render();
		moon.render();

		skybox.render();

		/* ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData()); */

		glfwSwapBuffers(window);
	}

	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();
	
	return EXIT_SUCCESS;
}