#ifndef SCENEMANAGER_HPP
#define SCENEMANAGER_HPP

#include <map>
#include <memory>

#include "Camera.hpp"
#include "Skybox.hpp"
#include "Utils.hpp"
#include "InstancedModel.hpp"
#include "TransformFeedbackParticleSystem.hpp"
#include "NameGenerator.hpp"
#include "LightManager.hpp"
#include "ModelLoader.hpp"

namespace plp
{

class SceneNode;

class SceneManager
{
	
public:

	struct SceneNodeInfos
	{
		std::shared_ptr<SceneNode> node;
		bool shouldRender = true;
	};

	struct ModelInfos {
		std::shared_ptr<Model> model;
	};

	SceneManager();

	SceneManager(SceneManager&) = delete;
	SceneManager& operator=(SceneManager&) = delete;

	SceneManager(SceneManager&&) = default;
	SceneManager& operator=(SceneManager&&) = default;

	[[nodiscard]] Opt<Texture> getTexture(std::string const& name) const;

	[[nodiscard]] Opt<SceneNode> loadSceneFromFile(std::filesystem::path const& path);
	[[nodiscard]] Opt<Texture2D> loadTextureFromFile(std::string const& name, std::filesystem::path const& filename);
	[[nodiscard]] bool loadSkyboxFromFiles(std::array<std::filesystem::path, 6> const& filenames);

	Opt<Model> addModel(std::string name, Model&& model, unsigned int instances = 1, bool suffix = false);

	bool addLight(LightManager::Light const& light);

	[[nodiscard]] Opt<ShaderProgram> addShaderProgram(std::string const& name, ShaderProgram&& program);

	[[nodiscard]] Opt<ShaderProgram> addShaderProgram(std::string const& name, std::shared_ptr<ShaderProgram> const& program);

	[[nodiscard]] Opt<SceneNode> createSceneNode(std::string const& name, bool suffix = false);

	[[nodiscard]] Opt<SceneNode> createSceneNode(std::string const& name, std::shared_ptr<Model> renderable, bool suffix = false);

	[[nodiscard]] std::optional<std::pair<std::shared_ptr<SceneNode>, std::shared_ptr<Model>>>
	createSceneNode(std::string const& name, std::shared_ptr<RawModel> const& model, std::shared_ptr<ShaderProgram> const& shader, bool suffix = false);

	[[nodiscard]] Opt<SceneNode> createSceneNode(std::string const& name, std::shared_ptr<TransformFeedbackParticleSystem> const& system);

	[[nodiscard]] std::optional<Collection<SceneNode>>
	createInstancedSceneNodes(std::string const &name, std::shared_ptr<InstancedModel> model, std::shared_ptr<SceneNode> parent = nullptr);

	[[nodiscard]] std::shared_ptr<SceneNode> duplicateSceneNode(std::shared_ptr<SceneNode> const& node, SceneNode* parent);

	[[nodiscard]] std::shared_ptr<SceneNode> duplicateSceneNode(std::shared_ptr<SceneNode> const& node);

	[[nodiscard]] Opt<SceneNode> duplicateSceneNode(std::string const& name);

	bool enableRender(std::string const &name, bool enable = true);

	void render() const;
 
private:

	Opt<SceneNode> tryEmplaceSceneNode(std::string name, bool suffix = false);

	void createTransformationBuffer(unsigned int nodeCount);

	void addNodeTransform();

protected:

	std::unique_ptr<Camera> camera;
	std::unique_ptr<Skybox> skybox;
	std::unique_ptr<LightManager> light_manager;

	template<typename T>
	using SharedMap = std::unordered_map<std::string, std::shared_ptr<T>>;
	
	SharedMap<Texture2D> textures;
	/* SharedMap<ShaderObject> objects; */
	SharedMap<ShaderProgram> programs;
	std::unordered_map<std::string, SceneNodeInfos> nodes;
	std::unordered_map<std::string, ModelInfos> models;

	Collection<InstancedModel> instanced_models;

	NameGenerator nodeNameDomain, meshNameDomain;

};

} // namespace plp


#endif