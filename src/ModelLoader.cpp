#include "ModelLoader.hpp"
#include "Shaders/ShaderBuilder.hpp"
#include "Model.hpp"
#include "SceneManager.hpp"

#include <assimp/Importer.hpp>      // C++ importer interface
#include <assimp/scene.h>           // Output data structure
#include <assimp/postprocess.h>     // Post processing flags

namespace plp
{

namespace 
{

class ModelLoaderImpl {

public:

	const aiScene* loadSceneFromFile(std::filesystem::path const &path);

	static std::optional<std::vector<ModelBuilder>>
	loadModelsFromScene(std::filesystem::path const &path, SceneManager& scene, const aiScene* assimpScene);

	static std::optional<ModelBuilder>
	loadNthModelFromScene(std::filesystem::path const &path, SceneManager& scene, const aiScene* assimpScene, unsigned int index);

	static ModelLoaderImpl& getInstance()
	{
		return instance;
	}

private:

	ModelLoaderImpl() = default;

	Assimp::Importer importer;

	static ModelLoaderImpl instance;

};

ModelLoaderImpl ModelLoaderImpl::instance;

} // namespace 


std::shared_ptr<ShaderProgram> ModelLoader::basicModelShader;

const aiScene* ModelLoaderImpl::loadSceneFromFile(std::filesystem::path const &path)
{
	std::cout << "Loading scene: " << path << std::endl;
	// And have it read the given file with some example postprocessing
	// Usually - if speed is not the most important aspect for you - you'll
	// probably to request more postprocessing than we do in this example.
	const aiScene *assimpScene = importer.ReadFile(path,
		aiProcess_Triangulate |
		aiProcess_GenSmoothNormals |
		aiProcess_JoinIdenticalVertices |
		aiProcess_GenBoundingBoxes);

	// If the import failed, report it
	if (nullptr == assimpScene)
		std::cerr << "Error while loading " << path << std::endl;
	return assimpScene;
}

Opt<Texture> loadTextureFromMaterial(
	SceneManager &scene, aiMaterial *assimpMaterial, aiTextureType type, unsigned int index
)
{
}

static Opt<Texture> getTexture(
	std::filesystem::path const &path, SceneManager &scene, const aiScene *assimpScene,
	const aiString &texture_path
)
{

	auto fullPath = path.parent_path().append(texture_path.data);
	auto tex = scene.getTexture(fullPath);
	if (tex)
		return tex.value();
	const aiTexture *embedded = assimpScene->GetEmbeddedTexture(texture_path.data);
	if (embedded != nullptr)
	{
#ifndef NDEBUG
		std::println(
			std::cout, "Loading embedded texture ({}, {}): {}", embedded->mWidth, embedded->mHeight,
			embedded->achFormatHint
		);
#endif
		return scene.addTexture(
			fullPath, Texture2D::createFromMemory(embedded->pcData, embedded->mWidth).value()
		);
	}
#ifndef NDEBUG
	std::println(std::cout, "Loading texture: {}...", fullPath.c_str());
#endif
	return scene.loadTextureFromFile(fullPath, fullPath);
}

constexpr ModelBuilder::TextureFunction functions[aiTextureType_REFLECTION + 1] = {
	[aiTextureType_NONE] = ModelBuilder::TEXTURE_DIFFUSE,
	[aiTextureType_DIFFUSE] = ModelBuilder::TEXTURE_DIFFUSE,
	[aiTextureType_SPECULAR] = ModelBuilder::TEXTURE_SPECULAR,
	[aiTextureType_AMBIENT] = ModelBuilder::TEXTURE_AMBIENT,
	[aiTextureType_EMISSIVE] = ModelBuilder::TEXTURE_EMISSIVE,
	[aiTextureType_HEIGHT] = ModelBuilder::TEXTURE_HEIGHT,
	[aiTextureType_NORMALS] = ModelBuilder::TEXTURE_NORMAL,
	[aiTextureType_SHININESS] = ModelBuilder::TEXTURE_SHININESS,
	[aiTextureType_OPACITY] = ModelBuilder::TEXTURE_OPACITY,
	[aiTextureType_DISPLACEMENT] = ModelBuilder::TEXTURE_DISPLACEMENT,
	[aiTextureType_LIGHTMAP] = ModelBuilder::TEXTURE_LIGHTMAP,
	[aiTextureType_REFLECTION] = ModelBuilder::TEXTURE_REFLECTION,
};

std::optional<ModelBuilder> ModelLoaderImpl::loadNthModelFromScene(
	std::filesystem::path const &path, SceneManager &scene, const aiScene *assimpScene,
	unsigned int index
)
{
	if(!assimpScene->HasMeshes() || index >= assimpScene->mNumMeshes) {
		std::cout << "Mesh n°" << index << " doesn't exist in " << path << std::endl;
		return std::nullopt;
	}

	const aiMesh *mesh = assimpScene->mMeshes[index];

#ifndef NDEBUG
	std::println(std::cout, "Load mesh n°{}, name = \"{}\"", index, mesh->mName.C_Str());
#endif

	std::size_t nbVerticesToDraw{mesh->HasFaces() ? 3 * mesh->mNumFaces : mesh->mNumVertices};
	plp::ModelBuilder builder(nbVerticesToDraw);
	builder.setName(mesh->mName.C_Str());

	if (assimpScene->HasMaterials())
	{
		unsigned int matIndex = mesh->mMaterialIndex;
		if (matIndex >= assimpScene->mNumMaterials)
		{
			std::println(
				std::cerr,
				"Material index of mesh n°{} is greater than the number of materials loaded.", index
			);
			return std::nullopt;
		}

		const aiMaterial *mat = assimpScene->mMaterials[matIndex];

#ifndef NDEBUG
		std::println(
			std::cout, "Loading material nº{} \"{}\"...", matIndex, mat->GetName().C_Str()
		);
		aiColor3D diffuse, ambient, specular, emissive;
		float shininess;
		mat->Get(AI_MATKEY_COLOR_DIFFUSE, diffuse);
		mat->Get(AI_MATKEY_COLOR_SPECULAR, specular);
		mat->Get(AI_MATKEY_COLOR_AMBIENT, ambient);
		mat->Get(AI_MATKEY_COLOR_EMISSIVE, emissive);
		mat->Get(AI_MATKEY_SHININESS, shininess);
		builder.setMaterial({
			.ambient = {ambient.r, ambient.g, ambient.b, 0xFF},
			.diffuse = {diffuse.r, diffuse.g, diffuse.b, 0xFF},
			.specular = {specular.r, specular.g, specular.b},
			.shininess = shininess,
		});
#endif
		for (auto type = aiTextureType_DIFFUSE; type <= aiTextureType_REFLECTION;
			 type = static_cast<aiTextureType>(type + 1))
		{
			if (int textureCount = mat->GetTextureCount(type); textureCount > 0)
			{
				aiString Path;
#ifndef NDEBUG
				std::println(
					std::cout, "Type nº{} has {} textures", std::to_underlying(type), textureCount
				);
#endif
				mat->GetTexture(type, 0, &Path, nullptr, nullptr, nullptr, nullptr, nullptr);
				if (auto texture = getTexture(path, scene, assimpScene, Path); texture)
				{
					(*texture)->setSmooth(true);
					if (!(*texture)->generateMipmap())
						std::println(std::cerr, "Failed to generate mipmap");
					builder.addTexture(*texture, functions[type]);
				}
				else
					std::println(std::cerr, "Failed to load texture {}", Path.C_Str());
			}
		}
	}

	if (mesh->HasPositions())
	{
		glm::vec3 min(mesh->mAABB.mMin.x, mesh->mAABB.mMin.y, mesh->mAABB.mMin.z);
		glm::vec3 max(mesh->mAABB.mMax.x, mesh->mAABB.mMax.y, mesh->mAABB.mMax.z);
		glm::vec3 center(0.5f * (min + max)), extent(0.5f * (max - min));
		builder.setBoundingBox(center, extent);
		std::cout << "Center: " << center.x << ", " << center.y << ", " << center.z << std::endl;
		std::cout << "Extent: " << extent.x << ", " << extent.y << ", " << extent.z << std::endl;
		builder.addBuffer(std::span(mesh->mVertices, mesh->mNumVertices), {POSITIONS_3D});
	}
	if (mesh->HasNormals())
		builder.addBuffer(std::span(mesh->mNormals, mesh->mNumVertices), {NORMALS_3D});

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
		builder.addBuffer(std::span(uvs), {TEXCOORDS});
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
		builder.setElementBuffer(std::span(elements));
	}

	return builder;
}

std::optional<std::vector<ModelBuilder>> ModelLoaderImpl::loadModelsFromScene(std::filesystem::path const &path, SceneManager& scene, const aiScene* assimpScene)
{
	std::vector<ModelBuilder> models;
	if (assimpScene->HasMeshes())
	{
		std::cout << assimpScene->mNumMeshes << " meshes to load." << std::endl;
		for (unsigned i = 0; i < assimpScene->mNumMeshes; i++)
		{
			auto model = loadNthModelFromScene(path, scene, assimpScene, i);
			if(!model)
				return std::nullopt;
			models.push_back(model.value());
		}
	}
	return models;
}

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
		{position.x, position.y, position.z}, {rotation.w, rotation.x, rotation.y, rotation.z},
		{scaling.x, scaling.y, scaling.z}
	);

	for (unsigned i = 0; i < node->mNumMeshes; i++) {
		parentNode->addModel(models[node->mMeshes[i]]);
	}

	// continue for all child nodes
	for (unsigned i = 0; i < node->mNumChildren; i++) {
		auto childNode = scene.createSceneNode(node->mChildren[i]->mName.C_Str(), parentNode);
		copyNodesWithMeshes(scene, models, node->mChildren[i], childNode);
	}
}

Opt<SceneNode> ModelLoader::loadSceneFromFile(SceneManager &scene, std::filesystem::path const &path)
{
	const aiScene* assimpScene = ModelLoaderImpl::getInstance().loadSceneFromFile(path);
	if(!assimpScene)
		return std::nullopt;
	// Now we can access the file's contents.

	auto ret = ModelLoaderImpl::loadModelsFromScene(path, scene, assimpScene);
	if(!ret) {
		std::cerr << "Error: Failed to upload model from scene" << std::endl;
		return std::nullopt;
	}
	
	std::vector<ModelBuilder> model_builders = std::move(ret.value());
	Collection<Model> models;
	for (auto &builder : model_builders)
	{
		auto model = builder.create();
		if (!model)
		{
			std::cerr << "Error: Failed to build model: " << builder.getName() << std::endl;
			return std::nullopt;
		}
		auto shared_model = scene.addModel(builder.getName(), std::move(model.value()), true);
		if(!shared_model) {
			std::cerr << "Error: Failed to add node: " << builder.getName() << std::endl;
			return std::nullopt;
		}
		models.push_back(shared_model.value());
	}

	aiNode* assimpRootNode = assimpScene->mRootNode;
	auto rootNode = scene.createSceneNode(assimpRootNode->mName.C_Str());
	copyNodesWithMeshes(scene, models, assimpRootNode, rootNode);

	if (assimpScene->HasLights())
	{
		for (unsigned i = 0; i < assimpScene->mNumLights; i++)
		{
			aiLight *assimpLight = assimpScene->mLights[i];
			Light light = {
				.constant = assimpLight->mAttenuationConstant,
				.linear = assimpLight->mAttenuationLinear,
				.quadratic = assimpLight->mAttenuationQuadratic,
				.position = glm::vec4(
					assimpLight->mPosition.x, assimpLight->mPosition.y, assimpLight->mPosition.z,
					1.f
				),
				.direction = glm::vec4(
					assimpLight->mDirection.x, assimpLight->mDirection.y, assimpLight->mDirection.z,
					1.f
				),
				.ambient = glm::vec4(
					assimpLight->mColorAmbient.r, assimpLight->mColorAmbient.g,
					assimpLight->mColorAmbient.b, 1.f
				),
				.diffuse = glm::vec4(
					assimpLight->mColorDiffuse.r, assimpLight->mColorDiffuse.g,
					assimpLight->mColorDiffuse.b, 1.f
				),
				.specular = glm::vec4(
					assimpLight->mColorSpecular.r, assimpLight->mColorSpecular.g,
					assimpLight->mColorSpecular.b, 1.f
				),
			};
			switch (assimpScene->mLights[i]->mType)
			{
			case aiLightSource_POINT:
				light.type = Light::POINT;
				break;
			case aiLightSource_DIRECTIONAL:
				light.type = Light::DIRECTIONAL;
				break;
			case aiLightSource_SPOT:
			case aiLightSource_AMBIENT:
			case aiLightSource_AREA:
			default:
				std::cerr << "Warning: unsupported light type" << std::endl;
			}
			scene.addLight(light);
		}
	}

	return rootNode;
}

std::optional<std::vector<ModelBuilder>> ModelLoader::loadModelsFromFile(SceneManager &scene, std::filesystem::path const &path)
{
	const aiScene* assimpScene = ModelLoaderImpl::getInstance().loadSceneFromFile(path);
	if(!assimpScene)
		return std::nullopt;
	// Now we can access the file's contents.

	return ModelLoaderImpl::loadModelsFromScene(path, scene, assimpScene);
}

std::optional<ModelBuilder> ModelLoader::loadNthModelFromFile(SceneManager &scene, std::filesystem::path const &path, unsigned int index)
{
	const aiScene* assimpScene = ModelLoaderImpl::getInstance().loadSceneFromFile(path);
	if(!assimpScene)
		return std::nullopt;
	// Now we can access the file's contents.

	return ModelLoaderImpl::loadNthModelFromScene(path, scene, assimpScene, index);
}

std::shared_ptr<ShaderProgram> ModelLoader::getBasicModelShader()
{
	if (!basicModelShader)
	{
		ShaderBuilder builder;
		builder.addShader(ShaderBuilder::getCommonShader(VERTEX_TEXTURE_SOURCE));
		builder.addShader(ShaderBuilder::getCommonShader(FRAGMENT_TEXTURE_SOURCE));
		basicModelShader = std::make_shared<ShaderProgram>(builder.createProgram().value());
	}
	return basicModelShader;
}

} // namespace plp
