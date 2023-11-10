#ifndef SCENEMANAGER_HPP
#define SCENEMANAGER_HPP

#include <map>
#include <memory>
#include <mutex>
#include <thread>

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
		std::uint16_t transformIndex;
	};

	struct ModelInfos {
		std::shared_ptr<Model> model;
	};

	struct TransformData {
		std::uint32_t parentIndex;
		std::uint32_t boundingBoxIndex;
		std::uint32_t shouldUpdate;
		glm::mat4 model;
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

	Opt<Model> addModel(std::string name, Model&& model, bool suffix = false);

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

	[[nodiscard]] std::shared_ptr<SceneNode> duplicateSceneNode(std::shared_ptr<SceneNode> const& node, std::shared_ptr<SceneNode> parent);

	[[nodiscard]] std::shared_ptr<SceneNode> duplicateSceneNode(std::shared_ptr<SceneNode> const& node);

	[[nodiscard]] Opt<SceneNode> duplicateSceneNode(std::string const& name);

	bool enableRender(std::string const &name, bool enable = true);
	
	void render();
 
private:

	void updateNodesTransforms();

	Opt<SceneNode> tryEmplaceSceneNode(std::string name, bool suffix = false, std::shared_ptr<SceneNode> parent = nullptr);

	void addNodeTransform();

protected:

	static constexpr unsigned int INITIAL_NODE_CAPACITY = 128;
	unsigned int nodeCapacity = INITIAL_NODE_CAPACITY;

	MappedBufferStorage<TransformData[]> localTransforms;

	std::unique_ptr<Camera> camera;
	std::unique_ptr<Skybox> skybox;
	std::unique_ptr<LightManager> light_manager;

	template<typename T>
	using SharedMap = std::unordered_map<std::string, std::shared_ptr<T>>;
	
	SharedMap<Texture2D> textures;
	/* SharedMap<ShaderObject> objects; */
	SharedMap<ShaderProgram> programs;
	std::unordered_map<std::string, SceneNodeInfos> nodes;
	std::shared_ptr<SceneNode> rootNode;
	std::unordered_map<std::string, ModelInfos> models;

	Collection<InstancedModel> instanced_models;

	NameGenerator nodeNameDomain, meshNameDomain;

};

} // namespace plp


#endif