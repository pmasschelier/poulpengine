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

void update(GLFWwindow* window, plp::Model& teapot) {
	commonKeyboardUpdate(window);

	if(keyboard.key[GLFW_KEY_SPACE]) {
		keyboard.key[GLFW_KEY_SPACE] = false;
		currentMaterial = (currentMaterial + 1) % materials.size();
		teapot.setMaterial(materials[currentMaterial]);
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
	lightman.addDirectionalLight({ 0.f, -2.f, 5.f }, glm::vec3(1.f));

	loadMaterial("ressources/materials.csv");
	plp::Model teapotModel(rawteapot, shader, materials[currentMaterial]);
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
		skybox.render();

		glfwSwapBuffers(window);
		glfwPollEvents();
	}
	
	return EXIT_SUCCESS;
}