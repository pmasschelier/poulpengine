#ifndef MODELLOADER_HPP
#define MODELLOADER_HPP

#include <assimp/Importer.hpp>      // C++ importer interface
#include <assimp/scene.h>           // Output data structure
#include <assimp/postprocess.h>     // Post processing flags

#include <filesystem>

#include "SceneNode.hpp"
#include "SceneManager.hpp"

namespace plp
{

class ModelLoader
{

public:

	[[nodiscard]] Opt<SceneNode> loadFromFile(SceneManager& scene, std::filesystem::path const& path);

private:

	[[nodiscard]] Opt<SceneNode> loadFromScene(SceneManager& scene, std::filesystem::path const &path, const aiScene* assimpScene);
	
	Assimp::Importer importer;

};

} // namespace plp


#endif