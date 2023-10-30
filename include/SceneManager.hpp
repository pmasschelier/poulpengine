#ifndef SCENEMANAGER_HPP
#define SCENEMANAGER_HPP

#include <map>
#include <memory>

#include "Camera.hpp"
#include "Skybox.hpp"
#include "ModelLoader.hpp"
#include "Utils.hpp"
#include "Model.hpp"
#include "TransformFeedbackParticleSystem.hpp"

namespace plp
{

class SceneManager
{
	
public:

	SceneManager() = default;

	SceneManager(SceneManager&) = delete;
	SceneManager& operator=(SceneManager&) = delete;

	SceneManager(SceneManager&&) = default;
	SceneManager& operator=(SceneManager&&) = default;

	[[nodiscard]] Opt<Texture> getTexture(std::string const& name) const;

	[[nodiscard]] Opt<SceneNode> loadSceneFromFile(std::string const& name, std::filesystem::path const& path);
	[[nodiscard]] Opt<Texture2D> loadTextureFromFile(std::string const& name, std::filesystem::path const& filename);
	[[nodiscard]] bool loadSkyboxFromFiles(std::array<std::filesystem::path, 6> const& filenames);
	/* [[nodiscard]] Opt<ShaderObject> loadShaderObjectFromFile(ShaderObject::Type shaderType, std::string const& name, std::filesystem::path const &filename); */

	[[nodiscard]] bool addShaderProgram(std::string const& name, std::shared_ptr<ShaderProgram> const& program);

	[[nodiscard]] bool addSceneNode(std::string const& name, std::shared_ptr<SceneNode> const& node);

	[[nodiscard]] Opt<SceneNode> createSceneNode(std::string const& name);

	[[nodiscard]] Opt<SceneNode> createSceneNode(std::string const& name, std::shared_ptr<Renderable> renderable);

	[[nodiscard]] std::optional<std::pair<std::shared_ptr<SceneNode>, std::shared_ptr<Model>>>
	createSceneNode(std::string const& name, std::shared_ptr<RawModel> const& model, std::shared_ptr<ShaderProgram> const& shader);

	[[nodiscard]] Opt<SceneNode> createSceneNode(std::string const& name, std::shared_ptr<TransformFeedbackParticleSystem> const& system);

	void render() const;

protected:

	std::unique_ptr<Camera> camera;
	std::unique_ptr<Skybox> skybox;

	template<typename T>
	using SharedMap = std::unordered_map<std::string, std::shared_ptr<T>>;
	
	SharedMap<Texture2D> textures;
	/* SharedMap<ShaderObject> objects; */
	SharedMap<ShaderProgram> programs;
	SharedMap<SceneNode> nodes;

};

} // namespace plp


#endif