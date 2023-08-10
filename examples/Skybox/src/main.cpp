#include "../../common/common.hpp"

#include <fstream>

#include <Skybox.hpp>
#include <Teapot.hpp>
#include <Model.hpp>
#include <LightManager.hpp>

#include <ranges>


std::vector<std::string> names;
std::vector<plp::Model::Material> materials;
std::size_t currentMaterial{};

void loadMaterial(std::filesystem::path const& filename) {
	std::ifstream file(filename);
    std::stringstream sstr;
    std::string str;

    if(file) {
        std::getline(file, str);
        while(!file.eof()) {
            plp::Model::Material m;
            char c;
            std::stringstream name;
            while(file.get(c) && c != '\t')
                name << c;
            file >> m.ambient.x >> m.ambient.y >> m.ambient.z;
            file >> m.diffuse.x >> m.diffuse.y >> m.diffuse.z;
            file >> m.specular.x >> m.specular.y >> m.specular.z;
            file >> m.shininess;
            m.shininess *= 128.f;
#ifdef DEBUG
            std::cout << name.str() << std::endl;
            std::cout << m.ambiant.x << " - " << m.ambiant.y << " - " << m.ambiant.z << std::endl;
            std::cout << m.diffuse.x << " - " << m.diffuse.y << " - " << m.diffuse.z << std::endl;
            std::cout << m.specular.x << " - " << m.specular.y << " - " << m.specular.z << std::endl;
            std::cout << m.shininess << std::endl;
#endif
			names.push_back(name.str());
            materials.push_back(m);
        }
    }
}

bool showNormals = false;

void update(GLFWwindow* window, plp::Model& teapot) {
	commonKeyboardUpdate(window);

	if(keyboard.key[GLFW_KEY_SPACE]) {
		keyboard.key[GLFW_KEY_SPACE] = false;
		currentMaterial = (currentMaterial + 1) % materials.size();
		teapot.setMaterial(materials[currentMaterial]);
	}
	if(keyboard.key[GLFW_KEY_N]) {
		keyboard.key[GLFW_KEY_N] = false;
		showNormals = !showNormals;
	}

	keyboard.ack = true;
}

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

	/* skybox.loadFromFiles({
		"ressources/skybox/left.png",
		"ressources/skybox/right.png",
		"ressources/skybox/top.png",
		"ressources/skybox/bottom.png",
		"ressources/skybox/front.png",
		"ressources/skybox/back.png",
	}); */

	auto rawteapot = std::make_shared<plp::RawModel>(plp::createTeapot());

	auto shaderCommon = std::make_shared<plp::ShaderProgram>();
	shaderCommon->addShader(plp::ShaderObject::getShader(plp::VERTEX_PASSTHROUGH_SOURCE));
	shaderCommon->addFile("ressources/shaders/teapot.cs", GL_TESS_CONTROL_SHADER);
	shaderCommon->addFile("ressources/shaders/teapot.es", GL_TESS_EVALUATION_SHADER);

	if(!shaderCommon->load(true)) {
		shaderCommon->outputInfoLog(std::cerr);
		return EXIT_FAILURE;
	}

	auto teapotLighting = plp::ShaderProgram::createStandaloneShaderFromFile("ressources/shaders/teapot.frag", GL_FRAGMENT_SHADER);
	if(!teapotLighting->linkedSuccessfully()) {
		teapotLighting->outputInfoLog(std::cerr);
		return EXIT_FAILURE;
	}

	auto shaderNormals = std::make_shared<plp::ShaderProgram>();
	shaderNormals->addFile("ressources/shaders/normals.geom", GL_GEOMETRY_SHADER);
	shaderNormals->addFile("ressources/shaders/normals.frag", GL_FRAGMENT_SHADER);

	if(!shaderNormals->load(true)) {
		shaderNormals->outputInfoLog(std::cerr);
		return EXIT_FAILURE;
	}

	auto pipeline = std::make_shared<plp::ProgramPipeline>();
	pipeline->useProgramStages(shaderCommon, GL_VERTEX_SHADER_BIT | GL_TESS_CONTROL_SHADER_BIT | GL_TESS_EVALUATION_SHADER_BIT);
	pipeline->useProgramStages(teapotLighting, GL_FRAGMENT_SHADER_BIT);
	
	plp::LightManager lightman;
	lightman.addDirectionalLight({ 0.f, -2.f, 5.f }, glm::vec3(1.f));

	loadMaterial("ressources/materials.csv");
	plp::Model teapotModel(rawteapot, pipeline);
	teapotModel.setMaterial(materials[currentMaterial]);
	teapotModel.setCullFace(false);

	double currentTime = glfwGetTime();
	double lastTime = currentTime;

	while(!glfwWindowShouldClose(window)) {

		currentTime = glfwGetTime();
		elapsedTime = currentTime - lastTime;
		lastTime = currentTime;

		update(window, teapotModel);

		plp::clear({ 0.2f, 0.3f, 0.3f, 1.0f });

		teapotModel.render();
		if(showNormals){
			pipeline->useProgramStages(shaderNormals, GL_GEOMETRY_SHADER_BIT | GL_FRAGMENT_SHADER_BIT);
			teapotModel.render();
			pipeline->useProgramStages(nullptr, GL_GEOMETRY_SHADER_BIT);
			pipeline->useProgramStages(teapotLighting, GL_FRAGMENT_SHADER_BIT);
		}
		
		skybox.render();

		glfwSwapBuffers(window);
		glfwPollEvents();
	}
	
	return EXIT_SUCCESS;
}