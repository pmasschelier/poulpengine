#include "SceneManager.hpp"
#include "Textures/Texture2D.hpp"

namespace plp
{

Opt<Texture> SceneManager::loadTextureFromFile(std::string const& name, std::filesystem::path const &filename)
{
	auto&& [it, occured] = textures.emplace(name, std::make_shared<Texture2D>());
	if(!occured) {
		std::cerr << "A texture with the name " << name << "already exists" << std::endl;
		return std::nullopt;
	}
	auto tex = dynamic_cast<Texture2D*>(it->second.get());
	if(tex->loadFromFile(filename)) {
		std::cerr << "Error while loading: " << filename << std::endl;
		textures.erase(it);
		return std::nullopt;
	}
	return it->second;
}

bool SceneManager::loadSkyboxFromFiles(std::array<std::filesystem::path, 6> const& filenames) {
	skybox = std::make_unique<Skybox>();
	return skybox->loadFromFiles(filenames);
}

/* Opt<ShaderObject> SceneManager::loadShaderObjectFromFile(ShaderObject::Type shaderType, std::string const& name, std::filesystem::path const &filename)
{
	auto [it, occured] = objects.emplace(name, new ShaderObject(shaderType));
	if(!occured) {
		std::cerr << "An object with the name " << name << "already exists" << std::endl;
		return std::nullopt;
	}
	ShaderObject* obj = it->second.get();
	if(!obj->loadFromFile(filename)) {
		std::cerr << "Error while loading: " << filename << std::endl;
		objects.erase(it);
		return std::nullopt;
	}
	return it->second;
} */

bool SceneManager::addShaderProgram(std::string const &name, std::shared_ptr<ShaderProgram> const &program)
{
	auto [_, occured] = programs.emplace(name, program);
	return occured;
}

Opt<SceneNode> SceneManager::createSceneNode(std::string const& name)
{
	auto [it, occured] = nodes.emplace(name, new SceneNode());
	if(!occured)
		return std::nullopt;
	return it->second;
}

Opt<SceneNode> SceneManager::createSceneNode(std::string const &name, std::shared_ptr<Renderable> renderable)
{
	auto [it, occured] = nodes.emplace(name, new SceneNode());
	if(!occured) {
		std::cerr << "An object with the name " << name << " already exists" << std::endl;
		return std::nullopt;
	}
	it->second->addModel({ renderable });
	return it->second;
}

std::optional<std::pair<std::shared_ptr<SceneNode>, std::shared_ptr<Model>>>
SceneManager::createSceneNode(std::string const &name, std::shared_ptr<RawModel> const &raw, std::shared_ptr<ShaderProgram> const &shader)
{
	auto model = std::make_shared<Model>(raw, shader);
	auto node = createSceneNode(name, model);
	return node.transform([&model](std::shared_ptr<SceneNode> node) { 
		return std::make_pair(node, model);
	});
}

Opt<SceneNode> SceneManager::createSceneNode(std::string const &name, std::shared_ptr<TransformFeedbackParticleSystem> const &system)
{
	return Opt<SceneNode>();
}

void SceneManager::render() const
{
	for(auto const& [_, node]: nodes)
		node->renderMeshes();
	if(skybox)
		skybox->render();
}

} // namespace plp
