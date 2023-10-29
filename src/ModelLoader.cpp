#include "ModelLoader.hpp"
#include "Shaders/ShaderBuilder.hpp"
#include "Model.hpp"

namespace plp
{

std::shared_ptr<ShaderProgram> basicModelShader;

std::shared_ptr<SceneNode> ModelLoader::loadFromFile(std::filesystem::path const &path)
{
	// And have it read the given file with some example postprocessing
	// Usually - if speed is not the most important aspect for you - you'll
	// probably to request more postprocessing than we do in this example.
	const aiScene *scene = importer.ReadFile(path,
		aiProcess_Triangulate |
		aiProcess_GenSmoothNormals |
		aiProcess_JoinIdenticalVertices |
		aiProcess_FlipWindingOrder);

	// If the import failed, report it
	if (nullptr == scene)
		return nullptr;

	// Now we can access the file's contents.
	return loadFromScene(path, scene);
}

template <typename T>
using Collection = std::vector<std::shared_ptr<T>>;

void copyNodesWithMeshes(
	Collection<Texture2D> const& textures,
	Collection<RawModel> const& meshes,
	aiNode *node,
	std::shared_ptr<SceneNode> parentNode,
	aiMatrix4x4 accTransform)
{
	std::shared_ptr<SceneNode> parent;
	aiMatrix4x4 transform;

	aiVector3D scaling, position;
	aiQuaternion rotation;
	accTransform.Decompose(scaling, rotation, position);
	parentNode->setTransformations(
		{position.x, position.y, position.z},
		{rotation.x, rotation.y, rotation.z, rotation.w},
		{scaling.x, scaling.y, scaling.z}
	);

	for (unsigned i = 0; i < node->mNumMeshes; i++)
	{
		auto newModel = std::make_shared<Model>(meshes[node->mMeshes[i]], basicModelShader);
		parentNode->addModel(newModel);
	}

	// continue for all child nodes
	for (unsigned i = 0; i < node->mNumChildren; i++) {
		auto childNode = std::make_shared<SceneNode>();
		parentNode->addChildNode(childNode);
		copyNodesWithMeshes(textures, meshes, node->mChildren[i], childNode, transform);
	}
}

std::shared_ptr<SceneNode> ModelLoader::loadFromScene(std::filesystem::path const &path, const aiScene *scene)
{
	Collection<Texture2D> textures(scene->mNumMaterials);
	Collection<RawModel> meshes(scene->mNumMeshes);

	if (scene->HasMaterials())
	{
		for (unsigned i = 0; i < scene->mNumMaterials; i++)
		{
			const aiMaterial *mat = scene->mMaterials[i];
			textures[i].reset();
			if (mat->GetTextureCount(aiTextureType_DIFFUSE) > 0)
			{
				aiString Path;

				if (mat->GetTexture(aiTextureType_DIFFUSE, 0, &Path, NULL, NULL, NULL, NULL, NULL) == AI_SUCCESS)
				{
					std::string fullPath = path.parent_path().append(Path.data);
					std::cout << "Loading texture " << fullPath << "..." << std::endl;
					textures[i] = std::make_shared<Texture2D>();

					if (!textures[i]->loadFromFile(fullPath))
						textures[i].reset();
				}
			}
		}
	}

	if (scene->HasMeshes())
	{
		for (unsigned i = 0; i < scene->mNumMeshes; i++)
		{
			const aiMesh *mesh = scene->mMeshes[i];

			if (mesh->HasPositions())
			{
				meshes[i]->addBuffer(std::span(mesh->mVertices, mesh->mNumVertices), 0, POSITIONS_3D);
			}
			if (mesh->HasNormals())
			{
				meshes[i]->addBuffer(std::span(mesh->mNormals, mesh->mNumVertices), 1, NORMALS_3D);
			}
			// TODO: Manage multitextured models
			if (mesh->HasTextureCoords(0))
			{
				meshes[i]->addBuffer(std::span(mesh->mTextureCoords[0], mesh->mNumUVComponents[0]), 2, TEXCOORDS);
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
				meshes[i]->setElementBuffer(std::span(elements));
			}
		}
	}

	if (!basicModelShader)
	{
		ShaderBuilder builder;
		builder.addShader(ShaderObject::getShader(VERTEX_TEXTURE_SOURCE));
		builder.addShader(ShaderObject::getShader(FRAGMENT_TEXTURE_SOURCE));
		basicModelShader = builder.createProgram().value();
	}

	auto rootNode = std::make_shared<SceneNode>();
	copyNodesWithMeshes(textures, meshes, scene->mRootNode, rootNode, aiMatrix4x4());

	return rootNode;
}

} // namespace plp
