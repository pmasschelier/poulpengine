#ifndef MODELLOADER_HPP
#define MODELLOADER_HPP

#include "SceneNode.hpp"
#include "Utils.hpp"
#include "Model.hpp"

namespace plp
{

class SceneManager;

class ModelLoader
{
private:

	ModelLoader();

public:

	[[nodiscard]] Opt<SceneNode> 
	static loadSceneFromFile(SceneManager &scene, std::filesystem::path const &path);

	[[nodiscard]] std::optional<Collection<Model>>
	static loadModelsFromFile(SceneManager &scene, std::filesystem::path const &path);

	[[nodiscard]] Opt<Model>
	static loadNthModelFromFile(SceneManager &scene, std::filesystem::path const &path, unsigned int index);

};

} // namespace plp


#endif