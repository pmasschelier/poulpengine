#include "SceneManager.hpp"
#include "Textures/Texture2D.hpp"
#include "ModelLoader.hpp"

namespace plp
{
SceneManager::SceneManager()
{
}

Opt<Texture> SceneManager::getTexture(std::string const &name) const
{
	auto tex = textures.find(name);
	if(tex == textures.end())
		return std::nullopt;
	return tex->second;
}

Opt<SceneNode> SceneManager::loadSceneFromFile(std::filesystem::path const &path)
{
	return ModelLoader::loadSceneFromFile(*this, path);
}

Opt<Texture2D> SceneManager::loadTextureFromFile(std::string const &name, std::filesystem::path const &filename)
{
	auto [it, occured] = textures.emplace(name, std::make_shared<Texture2D>());
	if(!occured) {
		std::cerr << "A texture with the name " << name << "already exists" << std::endl;
		return std::nullopt;
	}
	Image img;
	if(!img.loadFromFile(filename)) {
		std::cerr << "Error while loading: " << filename << " from Disk to RAM" << std::endl;
		goto fail;
	}
	if(!it->second->loadFromImage(img)) {
		std::cerr  << "Error while loading: " << filename << " from RAM to VRAM" << std::endl;
		goto fail;
	}
	return it->second;
fail:
	textures.erase(it);
	return std::nullopt;
}

bool SceneManager::loadSkyboxFromFiles(std::array<std::filesystem::path, 6> const& filenames) {
	skybox = std::make_unique<Skybox>();
	return skybox->loadFromFiles(filenames);
}

Opt<Model> SceneManager::addModel(std::string const &name, Model &&model, unsigned int instances)
{
	auto [it, occured] = models.emplace(name, ModelInfos {
		std::make_shared<Model>(std::forward<Model>(model))
	});
	if(!occured)
		return std::nullopt;
	return it->second.model;
}

Opt<ShaderProgram> SceneManager::addShaderProgram(std::string const &name, ShaderProgram &&program)
{
	return addShaderProgram(name, std::make_shared<ShaderProgram>(std::forward<ShaderProgram>(program)));
}

Opt<ShaderProgram> SceneManager::addShaderProgram(std::string const &name, std::shared_ptr<ShaderProgram> const &program)
{
	auto [it, occured] = programs.emplace(name, program);
	if(occured) 
		return it->second;
	return std::nullopt;
}

bool SceneManager::addLight(LightManager::Light const &light)
{
	if(!light_manager) {
		light_manager = std::make_unique<LightManager>();
		ShaderBuilder::loadCommonModule("/common/light_casters.glsl", LIGHT_CASTERS_GLSL_SOURCE);
	}
	return light_manager->addLight(light);
}

Opt<SceneNode> SceneManager::createSceneNode(std::string const& name, bool suffix)
{
	return tryEmplaceSceneNode(name, suffix);
}

Opt<SceneNode> SceneManager::createSceneNode(std::string const &name, std::shared_ptr<Renderable> renderable, bool suffix)
{
	auto ret = tryEmplaceSceneNode(name, suffix);
	if(ret)
		ret.value()->addModel(renderable);
	return ret;
}

std::optional<std::pair<std::shared_ptr<SceneNode>, std::shared_ptr<Model>>>
SceneManager::createSceneNode(std::string const &name, std::shared_ptr<RawModel> const &raw, std::shared_ptr<ShaderProgram> const &shader, bool suffix)
{
	auto model = std::make_shared<Model>(raw, shader);
	auto node = createSceneNode(name, model, suffix);
	return node.transform([&model](std::shared_ptr<SceneNode> node) { 
		return std::make_pair(node, model);
	});
}

Opt<SceneNode> SceneManager::createSceneNode(std::string const &name, std::shared_ptr<TransformFeedbackParticleSystem> const &system)
{
	auto ret = tryEmplaceSceneNode(name);
	if(ret)
		ret.value()->addParticleSystem(system);
	return ret;
}

std::optional<Collection<SceneNode>> SceneManager::createInstancedSceneNodes(std::string const &name, ModelBuilder builder, std::shared_ptr<ShaderProgram> program, unsigned int count)
{
	auto instancedBuffer = std::make_shared<MappedBufferStorage<ARRAY_BUFFER, SceneNode::TransformData[]>>(count * sizeof(SceneNode::TransformData));
	
	builder.addBuffer(
		instancedBuffer,
		{
			Attribute ( Attribute::FLOAT, Attribute::VEC4, Attribute::MODEL),
			Attribute ( Attribute::FLOAT, Attribute::VEC4, Attribute::MODEL + 1),
			Attribute ( Attribute::FLOAT, Attribute::VEC4, Attribute::MODEL + 2),
			Attribute ( Attribute::FLOAT, Attribute::VEC4, Attribute::MODEL + 3),
			Attribute ( Attribute::FLOAT, Attribute::VEC3, Attribute::INVERSED_TRANSPOSED_MODEL),
			Attribute ( Attribute::FLOAT, Attribute::VEC3, Attribute::INVERSED_TRANSPOSED_MODEL + 1),
			Attribute ( Attribute::FLOAT, Attribute::VEC3, Attribute::INVERSED_TRANSPOSED_MODEL + 2),
		},
		0, 1
	);

	auto model = builder.create(program);
	if(!model)
		return std::nullopt;
	
	auto shared_model = std::make_shared<InstancedModel<SceneNode::TransformData>>(std::move(model.value()), instancedBuffer, count);
	instanced_models.push_back(shared_model);
	Collection<SceneNode> nodes;
	for(unsigned i = 0; i < count; i++) {
		std::shared_ptr<SceneNode> node = tryEmplaceSceneNode(name, true).value();
		node->addModel(shared_model, i);
		nodes.push_back(node);
	}
	return nodes;
}

std::shared_ptr<SceneNode> SceneManager::duplicateSceneNode(std::shared_ptr<SceneNode> const& node)
{
	return duplicateSceneNode(node, node->getParent());
}

std::shared_ptr<SceneNode> SceneManager::duplicateSceneNode(std::shared_ptr<SceneNode> const &node, SceneNode *parent)
{
	auto copy = createSceneNode(node->getName(), true).value();
	copy->copyLocalTransform(*node);
	copy->copyObjects(*node);

	if(parent)
		parent->addChild(copy);
	
	for(auto const& child: node->getChildren())
		auto copy_child = duplicateSceneNode(child, copy.get());
	addNodeTransform();
	return copy;
}

Opt<SceneNode> SceneManager::duplicateSceneNode(std::string const &name)
{
	auto it = nodes.find(name);
	if(it == nodes.end()) {
		std::cerr << "There is no node with name " << name << std::endl;
		return std::nullopt;
	}
	auto copy = duplicateSceneNode(it->second.node);
	return copy;
}

void SceneManager::render() const
{
	// std::cout << "BEGIN RENDER" << std::endl;
	for(auto const& [name, infos]: nodes) {
		if(!infos.shouldRender)
			continue;
		auto parent = infos.node->getParent();
		// std::cout << "RENDER NODE : " << name << " (" << infos.node->childrenCount() << " child nodes, "<< infos.node->modelCount() << " models, parent = \"" << (parent ? parent->getName() : "[NONE]") << "\")" << std::endl;
		infos.node->renderMeshes();
	}
	for(auto const& instanced: instanced_models)
		instanced->getModel().render();
	if(skybox)
		skybox->render();
	for(auto const& [name, infos]: nodes) {
		if(!infos.shouldRender)
			continue;
		infos.node->renderParticleSystems();
	}
}

Opt<SceneNode> SceneManager::tryEmplaceSceneNode(std::string name, bool suffix)
{
	if(suffix)
		name = name_gen.addNameWithSuffix(name);
	else if(!name_gen.addName(name)) {
		std::cerr << "The name " << name << " is already used by another node" << std::endl;
		return std::nullopt;
	}
	std::cout << "CREATE NODE : " << name << std::endl;
	auto [it, occured] = nodes.try_emplace(name, std::make_shared<SceneNode>(name));
	assert(occured);
	addNodeTransform();
	return it->second.node;
}

void SceneManager::addNodeTransform()
{
	// nb_nodes++;
}

bool SceneManager::enableRender(std::string const &name, bool enable)
{
	auto it = nodes.find(name);
	if(it == nodes.end())
		return false;
	it->second.shouldRender = enable;
	return true;
}

} // namespace plp
