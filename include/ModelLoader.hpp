#ifndef MODELLOADER_HPP
#define MODELLOADER_HPP

#include <assimp/Importer.hpp>      // C++ importer interface
#include <assimp/scene.h>           // Output data structure
#include <assimp/postprocess.h>     // Post processing flags

#include <filesystem>

#include "SceneNode.hpp"

namespace plp
{

class ModelLoader
{

public:

	[[nodiscard]] std::shared_ptr<SceneNode> loadFromFile(std::filesystem::path const& path);

private:

	[[nodiscard]] std::shared_ptr<SceneNode> loadFromScene(std::filesystem::path const &path, const aiScene* scene);
	
	Assimp::Importer importer;

};

} // namespace plp


#endif