#include "ModelLoader.hpp"
#include "Shaders/ShaderBuilder.hpp"
#include "Model.hpp"

namespace plp
{

std::shared_ptr<ShaderProgram> basicModelShader;

Opt<SceneNode> ModelLoader::loadFromFile(SceneManager& scene, std::filesystem::path const &path)
{
	// And have it read the given file with some example postprocessing
	// Usually - if speed is not the most important aspect for you - you'll
	// probably to request more postprocessing than we do in this example.
	const aiScene *assimpScene = importer.ReadFile(path,
		aiProcess_Triangulate |
		aiProcess_GenSmoothNormals |
		aiProcess_JoinIdenticalVertices);

	// If the import failed, report it
	if (nullptr == assimpScene)
		return nullptr;

	// Now we can access the file's contents.
	return loadFromScene(scene, path, assimpScene);
}

template <typename T>
using Collection = std::vector<std::shared_ptr<T>>;

void copyNodesWithMeshes(
	SceneManager& scene,
	Collection<Model> const& models,
	aiNode *node,
	std::shared_ptr<SceneNode> parentNode)
{
	aiVector3D scaling, position;
	aiQuaternion rotation;

	node->mTransformation.Decompose(scaling, rotation, position);
	parentNode->setTransformations(
		{position.x, position.y, position.z},
		{rotation.x, rotation.y, rotation.z, rotation.w},
		{scaling.x, scaling.y, scaling.z}
	);

	for (unsigned i = 0; i < node->mNumMeshes; i++) {
		parentNode->addModel(models[node->mMeshes[i]]);
	}

	// continue for all child nodes
	for (unsigned i = 0; i < node->mNumChildren; i++) {
		auto childNode = scene.createSceneNode(node->mChildren[i]->mName.C_Str(), true).value();
		parentNode->addChild(childNode);
		copyNodesWithMeshes(scene, models, node->mChildren[i], childNode);
	}
}

Opt<SceneNode> ModelLoader::loadFromScene(SceneManager& scene, std::filesystem::path const &path, const aiScene *assimpScene)
{
	if (!basicModelShader)
	{
		ShaderBuilder builder;
		builder.addShader(ShaderObject::getShader(VERTEX_TEXTURE_SOURCE));
		builder.addShader(ShaderObject::getShader(FRAGMENT_TEXTURE_SOURCE));
		basicModelShader = builder.createProgram().value();
	}

	Collection<Texture> textures(assimpScene->mNumMaterials);
	Collection<Model> meshes(assimpScene->mNumMeshes);

	if (assimpScene->HasMaterials())
	{
		std::cout << assimpScene->mNumMaterials << " materials to load." << std::endl;
		for (unsigned i = 0; i < assimpScene->mNumMaterials; i++)
		{
			const aiMaterial *mat = assimpScene->mMaterials[i];
			textures[i].reset();
			std::cout << "Loading material n°" << i << "..." << std::endl;
			if (mat->GetTextureCount(aiTextureType_DIFFUSE) > 0)
			{
				aiString Path;

				if (mat->GetTexture(aiTextureType_DIFFUSE, 0, &Path, NULL, NULL, NULL, NULL, NULL) == AI_SUCCESS)
				{
					auto fullPath = path.parent_path().append(Path.data);
					auto tex = scene.getTexture(fullPath);
					if(tex) {
						textures[i] = tex.value();
					}
					else {
						std::cout << "Loading texture " << fullPath << "..." << std::endl;
						textures[i] = scene.loadTextureFromFile(fullPath, fullPath).value();
					}
				}
			}
			else
				std::cout << "Material n°" << i << " doesn't have a diffuse texture." << std::endl;
		}
	}

	if (assimpScene->HasMeshes())
	{
		std::cout << assimpScene->mNumMeshes << " meshes to load." << std::endl;
		for (unsigned i = 0; i < assimpScene->mNumMeshes; i++)
		{
			std::cout << "Load mesh n°" << i << std::endl;

			const aiMesh *mesh = assimpScene->mMeshes[i];
			if(mesh->mMaterialIndex >= textures.size()) {
				std::cerr << "Material index of mesh n°" << i << " is greater than the number of materials loaded." << std::endl;
				return std::nullopt;
			}

			auto rawmodel = std::make_shared<RawModel>(mesh->HasFaces() ? 3 * mesh->mNumFaces : mesh->mNumVertices);

			if (mesh->HasPositions())
			{
				rawmodel->addBuffer(std::span(mesh->mVertices, mesh->mNumVertices), 0, { Attribute::FLOAT, Attribute::VEC3, 0 });
			}
			if (mesh->HasNormals())
			{
				rawmodel->addBuffer(std::span(mesh->mNormals, mesh->mNumVertices), 1, NORMALS_3D);
			}
			// TODO: Manage multitextured models
			if (mesh->HasTextureCoords(0))
			{
				if(mesh->mNumUVComponents[0] != 2) {
					std::cerr << "Only 2D UVs are supported for models" << std::endl;
					return std::nullopt;
				}
				std::vector<glm::vec2> uvs;
				for(unsigned k = 0; k < mesh->mNumVertices; k++)
					uvs.push_back(glm::vec2(mesh->mTextureCoords[0][k].x, mesh->mTextureCoords[0][k].y));
				rawmodel->addBuffer(std::span(uvs), 2, TEXCOORDS);
			}
			if (mesh->HasFaces())
			{
				std::vector<unsigned int> elements;
				for (unsigned j = 0; j < mesh->mNumFaces; j++)
				{
					elements.push_back(mesh->mFaces[j].mIndices[0]);
					elements.push_back(mesh->mFaces[j].mIndices[1]);
					elements.push_back(mesh->mFaces[j].mIndices[2]);
				}
				rawmodel->setElementBuffer(std::span(elements));
			}

			meshes[i] = std::make_shared<Model>(rawmodel, basicModelShader);
			if(textures[mesh->mMaterialIndex])
				meshes[i]->addTexture(textures[mesh->mMaterialIndex]);
		}
	}

	aiNode* assimpRootNode = assimpScene->mRootNode;
	auto rootNode = scene.createSceneNode(assimpRootNode->mName.C_Str(), true).value();
	copyNodesWithMeshes(scene, meshes, assimpRootNode, rootNode);

	return rootNode;
}

} // namespace plp
