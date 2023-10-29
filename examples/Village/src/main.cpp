#include "../../common/common.hpp"

#include <fstream>

#include <Skybox.hpp>
#include <TransformFeedbackParticleSystem.hpp>
#include <Plane.hpp>
#include <ModelLoader.hpp>
#include <Model.hpp>
#include <SceneManager.hpp>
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
plp::SceneManager manager;

std::shared_ptr<plp::SceneNode> createFloor(plp::SceneManager& manager);
plp::TransformFeedbackParticleSystem createFire();
plp::TransformFeedbackParticleSystem createSnow();

int main(void)
{
	constexpr glm::ivec2 WSIZE(800, 800);
	GLFWwindow* window = glfw_init("Village", WSIZE);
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

	auto floor = createFloor(manager);
	auto fire = createFire();
	auto snow = createSnow();

	/* plp::ModelLoader loader;
	auto scheune = loader.loadFromFile("resources/models/scheune_3ds/scheune.3ds");
 */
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

		fire.updateParticles(elapsedTime);
		snow.updateParticles(elapsedTime);

		plp::clear({ 0.2f, 0.3f, 0.3f, 1.0f });
		
		floor->render();
		// scheune->render();
		skybox.render();
		fire.renderParticles(*camera);
		snow.renderParticles(*camera);

		/* ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData()); */

		glfwSwapBuffers(window);
	}

	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();
	
	return EXIT_SUCCESS;
}

std::shared_ptr<plp::SceneNode> createFloor(plp::SceneManager& manager) {
	builder.addShader(plp::ShaderObject::getShader(plp::VERTEX_TEXTURE_SOURCE));
	builder.addFile(plp::ShaderObject::FRAGMENT, "resources/shaders/floor.frag");
	auto program = builder.createProgram();

	auto floor = std::make_shared<plp::Model>(plp::Plane::getTexturedPlane(), program.value());
	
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

	floor->addTexture(snow_tex, "snow", 0);
	floor->addTexture(pavement_tex, "pavement", 1);
	floor->addTexture(path_tex, "path", 2);

	auto floorNode = manager.createSceneNode("plane", floor).value();

	floorNode->setScale({ 200.0, 1.0, 200.0 });

	return floorNode;
}

plp::TransformFeedbackParticleSystem createFire() {
	using namespace plp;

	auto fire_tex = std::make_shared<Texture2D>();
	fire_tex->loadFromFile("resources/textures/particles/fire.bmp");

	plp::TransformFeedbackParticleSystem fire;
	fire.init({
		1000,
		fire_tex,
		{
			{ ShaderObject::VERTEX, "resources/shaders/fire/fire_update.vert" },
			{ ShaderObject::GEOMETRY, "resources/shaders/fire/fire_update.geom" }
		},
		{
			{ ShaderObject::VERTEX, "resources/shaders/fire/fire_render.vert" },
			{ ShaderObject::GEOMETRY, "resources/shaders/fire/fire_render.geom" },
			{ ShaderObject::FRAGMENT, "resources/shaders/fire/fire_render.frag" }
		},
		{
			{ Attribute::FLOAT, Attribute::VEC3, 2, "outVelocity", false },
			{ Attribute::FLOAT, Attribute::SCALAR, 3, "outLifetime", true },
			{ Attribute::FLOAT, Attribute::SCALAR, 4, "outSize", true },
		},
		{
			{ "generatedPositionMin", Attribute::FLOAT, Attribute::VEC3 },
			{ "generatedPositionRange", Attribute::FLOAT, Attribute::VEC3 },
			{ "generatedVelocityMin", Attribute::FLOAT, Attribute::VEC3 },
			{ "generatedVelocityRange", Attribute::FLOAT, Attribute::VEC3 },
			{ "generatedLifetimeMin", Attribute::FLOAT, Attribute::SCALAR },
			{ "generatedLifetimeRange", Attribute::FLOAT, Attribute::SCALAR },
			{ "generatedSizeMin", Attribute::FLOAT, Attribute::SCALAR },
			{ "generatedSizeRange", Attribute::FLOAT, Attribute::SCALAR },
		}
	});

	fire.setGeneratedAmount(40, 0.01f);
	fire.setParameter("generatedPositionMin", glm::vec3(50.0f, 0.0f, 16.0f));
	fire.setParameter("generatedPositionRange", glm::vec3(4.0f, 0.0f, 4.0f));
	fire.setParameter("generatedVelocityMin", glm::vec3(-2.5f, 0.0f, -2.5f));
	fire.setParameter("generatedVelocityRange", glm::vec3(5.0f, 32.0f, 5.0f));

	fire.setParameter("generatedLifetimeMin", 2.5f);
	fire.setParameter("generatedLifetimeRange", 3.5f);
	fire.setParameter("generatedSizeMin", 0.1f);
	fire.setParameter("generatedSizeRange", 0.3f);

	fire.setRenderUniform("particlesColor", glm::vec3(0.83f, 0.435f, 0.0f));

	return fire;
}

plp::TransformFeedbackParticleSystem createSnow() {
	using namespace plp;

	auto snow_tex = std::make_shared<Texture2D>();
	snow_tex->loadFromFile("resources/textures/particles/snowflakes.bmp");

	plp::TransformFeedbackParticleSystem snow;
	snow.init({
		500'000,
		snow_tex,
		{
			{ ShaderObject::VERTEX, "resources/shaders/snow/snow_update.vert" },
			{ ShaderObject::GEOMETRY, "resources/shaders/snow/snow_update.geom" }
		},
		{
			{ ShaderObject::VERTEX, "resources/shaders/snow/snow_render.vert" },
			{ ShaderObject::GEOMETRY, "resources/shaders/snow/snow_render.geom" },
			{ ShaderObject::FRAGMENT, "resources/shaders/snow/snow_render.frag" }
		},
		{
			{ Attribute::FLOAT, Attribute::SCALAR, 2, "outSize", true },
			{ Attribute::FLOAT, Attribute::SCALAR, 3, "outAlpha", true },
			{ Attribute::UNSIGNED_INT, Attribute::SCALAR, 4, "outSnowflakeIndex", true },
		},
		{
			{ "generatedPositionMin", Attribute::FLOAT, Attribute::VEC3 },
			{ "generatedPositionRange", Attribute::FLOAT, Attribute::VEC3 },
			{ "generatedSizeMin", Attribute::FLOAT, Attribute::SCALAR },
			{ "generatedSizeRange", Attribute::FLOAT, Attribute::SCALAR },
			{ "generatedAlphaMin", Attribute::FLOAT, Attribute::SCALAR },
			{ "generatedAlphaRange", Attribute::FLOAT, Attribute::SCALAR },
		}
	});

	snow.setGeneratedAmount(40, 0.005f);
	snow.setParameter("generatedPositionMin", glm::vec3(0.f, 50.f, 0.f));
	snow.setParameter("generatedPositionRange", glm::vec3(200.f, 30.0, 200.f));

	snow.setParameter("generatedSizeMin", .15f);
	snow.setParameter("generatedSizeRange", .25f);

	snow.setParameter("generatedAlphaMin", .5f);
	snow.setParameter("generatedAlphaRange", .3f);

	snow.setRenderUniform("particlesColor", glm::vec3(0.85f, 0.85f, 0.85f));

	return snow;
}