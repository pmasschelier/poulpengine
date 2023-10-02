#include "../../common/common.hpp"

#include <fstream>

#include <Skybox.hpp>
#include <Teapot.hpp>
#include <Model.hpp>
#include <LightManager.hpp>
#include <SFML-based/Font.hpp>
#include <SFML-based/Text.hpp>

#include <ranges>

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include "glm/glm.hpp"

std::vector<const char*> names;
std::vector<plp::Model::Material> materials;
plp::Model::Material currentMaterialCopy;
int currentMaterial{};

void loadMaterial(std::filesystem::path const& filename) {
	std::ifstream file(filename);
    std::stringstream sstr;
    std::string str;

    if(file) {
#ifndef NDEBUG
		std::cout << std::endl;
		std::cout << std::setfill('-') << std::setw(20) << "";
		std::cout << " Materials ";
		std::cout << std::setfill('-') << std::setw(20) << "" << std::endl;
#endif
        std::getline(file, str);
        while(!file.eof()) {
            plp::Model::Material m;
            char c;
            std::stringstream name;
            while(file.get(c) && c != '\t') {
				if(c == '\n') continue;
                name << c;
			}
            file >> m.ambient.x >> m.ambient.y >> m.ambient.z;
            file >> m.diffuse.x >> m.diffuse.y >> m.diffuse.z;
            file >> m.specular.x >> m.specular.y >> m.specular.z;
            file >> m.shininess;
            m.shininess *= 128.f;
#ifndef NDEBUG
            std::cout << name.str() << " : " << std::endl;
            std::cout << "\tambient:\t" << m.ambient.x << " - " << m.ambient.y << " - " << m.ambient.z << std::endl;
            std::cout << "\tdiffuse:\t" << m.diffuse.x << " - " << m.diffuse.y << " - " << m.diffuse.z << std::endl;
            std::cout << "\tspecular:\t" << m.specular.x << " - " << m.specular.y << " - " << m.specular.z << std::endl;
            std::cout << "\tshininess:\t" << m.shininess << std::endl;
#endif
			names.push_back(strdup(name.str().c_str()));
            materials.push_back(m);
        }

		currentMaterialCopy = materials[currentMaterial];
    }
}

bool showNormals = false;
extern bool wireframeMode;
extern bool captureInput;

void update(GLFWwindow* window, plp::Model& teapot) {
	static int lastMaterial = currentMaterial;
	
	commonKeyboardUpdate(window);

	if(keyboard.key[GLFW_KEY_N]) {
		keyboard.key[GLFW_KEY_N] = false;
		showNormals = !showNormals;
	}
	if(keyboard.key[GLFW_KEY_SPACE]) {
		keyboard.key[GLFW_KEY_SPACE] = false;
		currentMaterial = (currentMaterial + 1) % materials.size();
	}
	if(currentMaterial != lastMaterial) {
		currentMaterialCopy = materials[currentMaterial];
		lastMaterial = currentMaterial;
	}
	teapot.setMaterial(currentMaterialCopy);

	keyboard.ack = true;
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
	camera->setRatio(WSIZE.x / WSIZE.y);
	camera->setPosition({ 0.f, 4.f, -10.f });
	camera->setTarget({ 0.f, 0.f, 0.f });

	plp::Skybox skybox;

	skybox.loadFromFiles({
		"resources/skybox/skybox_px.jpg",
		"resources/skybox/skybox_nx.jpg",
		"resources/skybox/skybox_py.jpg",
		"resources/skybox/skybox_ny.jpg",
		"resources/skybox/skybox_pz.jpg",
		"resources/skybox/skybox_nz.jpg",
	});

	/* skybox.loadFromFiles({
		"ressources/skybox/left.png",
		"ressources/skybox/right.png",
		"ressources/skybox/top.png",
		"ressources/skybox/bottom.png",
		"ressources/skybox/front.png",
		"ressources/skybox/back.png",
	}); */

	float teapotAngle = 0.f;

	auto rawteapot = std::make_shared<plp::RawModel>(plp::createTeapot());

	auto shaderCommon = std::make_shared<plp::ShaderProgram>();
	shaderCommon->addShader(plp::ShaderObject::getShader(plp::VERTEX_PASSTHROUGH_SOURCE));
	shaderCommon->addFile("resources/shaders/teapot.cs", GL_TESS_CONTROL_SHADER);
	shaderCommon->addFile("resources/shaders/teapot.es", GL_TESS_EVALUATION_SHADER);

	if(!shaderCommon->load(true)) {
		shaderCommon->outputInfoLog(std::cerr);
		return EXIT_FAILURE;
	}

	auto teapotLighting = plp::ShaderProgram::createStandaloneShaderFromFile("resources/shaders/teapot.frag", GL_FRAGMENT_SHADER);
	if(!teapotLighting->linkedSuccessfully()) {
		teapotLighting->outputInfoLog(std::cerr);
		return EXIT_FAILURE;
	}

	auto shaderNormals = std::make_shared<plp::ShaderProgram>();
	shaderNormals->addFile("resources/shaders/normals.geom", GL_GEOMETRY_SHADER);
	shaderNormals->addFile("resources/shaders/normals.frag", GL_FRAGMENT_SHADER);

	if(!shaderNormals->load(true)) {
		shaderNormals->outputInfoLog(std::cerr);
		return EXIT_FAILURE;
	}

	auto pipeline = std::make_shared<plp::ProgramPipeline>();
	pipeline->useProgram(shaderCommon);
	pipeline->useProgram(teapotLighting);
	
	plp::LightManager lightman;
	lightman.addDirectionalLight({ 0.f, -2.f, 5.f }, glm::vec3(1.f));

	loadMaterial("resources/materials.csv");
	plp::Model teapotModel(rawteapot, pipeline);
	teapotModel.setMaterial(currentMaterialCopy);
	teapotModel.setCullFace(false);

	// Setup Dear ImGui context
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();

	// Setup Platform/Renderer backends
	ImGui_ImplGlfw_InitForOpenGL(window, true);          // Second param install_callback=true will install GLFW callbacks and chain to existing ones.
	ImGui_ImplOpenGL3_Init();

	double currentTime = glfwGetTime();
	double lastTime = currentTime;
	plp::Model::QueryData data;

	/* plp::Camera::CameraUniformData d;
	std::cout << "Sizeof " << sizeof(d.projection) << ", offset " << offsetof(plp::Camera::CameraUniformData, projection) << std::endl;
	std::cout << "Sizeof " << sizeof(d.view) << ", offset " << offsetof(plp::Camera::CameraUniformData, view) << std::endl;
	std::cout << "Sizeof " << sizeof(d.projectionView) << ", offset " << offsetof(plp::Camera::CameraUniformData, projectionView) << std::endl;
	std::cout << "Sizeof " << sizeof(d.inversedTransposedView) << ", offset " << offsetof(plp::Camera::CameraUniformData, inversedTransposedView) << std::endl;
	std::cout << "Sizeof " << sizeof(d.position) << ", offset " << offsetof(plp::Camera::CameraUniformData, position) << std::endl; */

	while(!glfwWindowShouldClose(window)) {

		currentTime = glfwGetTime();
		elapsedTime = currentTime - lastTime;
		lastTime = currentTime;

		glfwPollEvents();
		update(window, teapotModel);

		if(captureInput) {
			io.ConfigFlags &= ~ImGuiConfigFlags_NavEnableKeyboard;	// Disable Keyboard Controls
			io.ConfigFlags &= ~ImGuiConfigFlags_NavEnableGamepad;	// Disable Gamepad Controls
			io.ConfigFlags |= ImGuiConfigFlags_NoMouse;				// Disable Mouse Controls
		}
		else {
			io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;	// Enable Keyboard Controls
			io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;	// Enable Gamepad Controls
			io.ConfigFlags &= ~ImGuiConfigFlags_NoMouse;			// Disable Mouse Controls
		}

		// Start the Dear ImGui frame
		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();

		{
			ImGui::Begin("Teapot options");

			ImGui::Checkbox("Capture events (Press P)", &captureInput);
			ImGui::Checkbox("Show normals (Press N)", &showNormals);
			ImGui::Checkbox("Wireframe mode (Press W)", &wireframeMode);

			ImGui::SeparatorText("Teapot rotation");
			ImGui::SliderAngle("Y-axis angle", &teapotAngle);
			ImGui::SeparatorText("Teapot material (Press Space)");
			ImGui::Combo("##Teapot material", &currentMaterial, names.data(), names.size());
			ImGui::Text("Ambient color");
			ImGui::ColorEdit3("##AmbientEdit", &currentMaterialCopy.ambient.r, ImGuiColorEditFlags_Float);
			ImGui::Text("Diffuse color");
			ImGui::ColorEdit3("##DiffuseEdit", &currentMaterialCopy.diffuse.r, ImGuiColorEditFlags_Float);
			ImGui::Text("Specular color");
			ImGui::ColorEdit3("##SpecularEdit", &currentMaterialCopy.specular.r, ImGuiColorEditFlags_Float);
			ImGui::Text("Shininess");
			ImGui::SliderFloat("##ShininessEdit", &currentMaterialCopy.shininess, 0.f, 128.f, "%.f");

			ImGui::SeparatorText("Statistics");
			ImGui::Text("Patches passed : %d", data.tess_control_shader_patches);
			ImGui::Text("Primitives generated : %d", data.primitives_generated);;
			ImGui::Text("ImGui average %.3f ms/frame (%.1f FPS)", 1000.0f / io.Framerate, io.Framerate);

			ImGui::End();
		}

		teapotAngle = teapotAngle + elapsedTime * 3.14f / 6.f;
		teapotModel.setRotation(glm::angleAxis(teapotAngle, glm::vec3(0.0, 1.0, 0.0)));

		plp::clear({ 0.2f, 0.3f, 0.3f, 1.0f });

		teapotModel.render(plp::Model::TESS_CONTROL_SHADER_PATCHES | plp::Model::PRIMITIVES_GENERATED, &data);
		if(showNormals){
			pipeline->useProgramStages(shaderNormals, GL_GEOMETRY_SHADER_BIT | GL_FRAGMENT_SHADER_BIT);
			teapotModel.render();
			pipeline->useProgramStages(nullptr, GL_GEOMETRY_SHADER_BIT);
			pipeline->useProgramStages(teapotLighting, GL_FRAGMENT_SHADER_BIT);
		}
		
		skybox.render();

		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

		glfwSwapBuffers(window);
	}

	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();
	
	return EXIT_SUCCESS;
}