#ifndef SCENEMANAGER_HPP
#define SCENEMANAGER_HPP

#include <map>
#include <memory>

#include "Camera.hpp"
#include "Skybox.hpp"
#include "ModelLoader.hpp"
#include "Utils.hpp"

namespace plp
{

class SceneManager
{
	
public:

	SceneManager(SceneManager&) = delete;
	SceneManager& operator=(SceneManager&) = delete;

	SceneManager(SceneManager&&) = default;
	SceneManager& operator=(SceneManager&&) = default;

	[[nodiscard]] Opt<Texture> loadTextureFromFile(std::string const& name, std::filesystem::path const& filename);
	[[nodiscard]] bool loadSkyboxFromFiles(std::array<std::filesystem::path, 6> const& filenames);
	[[nodiscard]] Opt<ShaderObject> loadShaderObjectFromFile(ShaderObject::Type shaderType, std::string const& name, std::filesystem::path const &filename);

	[[nodiscard]] Opt<SceneNode> createSceneNode(std::string const& name, std::shared_ptr<Renderable> renderable);

	void render() const;

protected:

	std::unique_ptr<Camera> camera;
	std::unique_ptr<Skybox> skybox;

	template<typename T>
	using SharedMap = std::unordered_map<std::string, std::shared_ptr<T>>;
	
	SharedMap<Texture> textures;
	SharedMap<ShaderObject> objects;
	SharedMap<ShaderProgram> programs;
	SharedMap<SceneNode> nodes;

};

} // namespace plp


#endif