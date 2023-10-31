#include "Shaders/ShaderBuilder.hpp"

#include <algorithm>
#include <iostream>

namespace plp
{

std::map<std::string, std::filesystem::path> ShaderBuilder::modulesLoaded;

static constexpr GLuint shaderTypeToBit(ShaderObject::Type type) {
	switch (type)
	{
	case		  GL_VERTEX_SHADER: return GL_VERTEX_SHADER_BIT;
	case		GL_GEOMETRY_SHADER: return GL_GEOMETRY_SHADER_BIT;
	case	GL_TESS_CONTROL_SHADER: return GL_TESS_CONTROL_SHADER_BIT;
	case GL_TESS_EVALUATION_SHADER: return GL_TESS_EVALUATION_SHADER_BIT;
	case		GL_FRAGMENT_SHADER: return GL_FRAGMENT_SHADER_BIT;
	default						  : return 0;
	}
}

static void bindCommonUniformBlocks(ShaderProgram& program) {
	program.bindUniformBlockToBindingPoint("Camera", ShaderProgram::CAMERA);
	program.bindUniformBlockToBindingPoint("Lights", ShaderProgram::LIGHTS);
	program.bindUniformBlockToBindingPoint("Material", ShaderProgram::MATERIAL);
}

Opt<ShaderProgram>
ShaderBuilder::createStandaloneShaderFromFile(ShaderObject::Type shaderType, std::filesystem::path const &filename, bool retrievable)
{
	auto program = std::shared_ptr<ShaderProgram>(new ShaderProgram);
	auto source = readFile(filename);
	if(!source)
		return std::nullopt;

	const char* c_source = source.value().c_str();
	program->id = glCreateShaderProgramv(shaderType, 1, &c_source);

	program->types = shaderTypeToBit(shaderType);
	program->separable = true;
	program->retrievable = retrievable;

	bindCommonUniformBlocks(*program);

	if(!program->linkedSuccessfully()) {
		program->outputInfoLog(std::cerr);
		return std::nullopt;
	}
	return program;
}

Opt<ShaderObject> ShaderBuilder::addFile(ShaderObject::Type shaderType, std::filesystem::path const &filename)
{
	auto shader = std::make_shared<ShaderObject>(shaderType);
	bool result = shader->loadFromFile(filename);
	if(result) {
		objects.push_back(shader);
		types |= shaderTypeToBit(shaderType);
	}
	return result ? std::optional(shader) : std::nullopt;
}

Opt<ShaderObject> ShaderBuilder::addSource(ShaderObject::Type shaderType, std::string const &name, std::string_view const &source)
{
	auto shader = std::make_shared<ShaderObject>(shaderType);
	bool result = shader->loadFromMemory(source, name);
	if(result) {
		objects.push_back(shader);
		types |= shaderTypeToBit(shaderType);
	}
	return result ? std::optional(shader) : std::nullopt;
}

bool ShaderBuilder::addShader(std::shared_ptr<ShaderObject> const &shader)
{
	if(!shader->isCompiled())
		return false;
	objects.push_back(shader);
	types |= shaderTypeToBit(shader->getType());
	return true;
}

bool ShaderBuilder::linkProgram(ShaderProgram &program, bool separable, bool retrievable)
{
#ifndef NDEBUG
	std::cout << "Linking shader program n°" << program.id << "..." << std::endl;
#endif

	for (auto &shader : objects)
	{
#ifndef NDEBUG
		std::cout << "Attach shader object n°" << shader->id << "..." << std::endl;
#endif
		glAttachShader(program.id, shader->id);
	}

	// can the program be bound for individual pipeline stages using UseProgramStages ?
	if (separable)
		glProgramParameteri(program.id, GL_PROGRAM_SEPARABLE, GL_TRUE);
	// can the program binary be retrieved later ?
	if (retrievable)
		glProgramParameteri(program.id, GL_PROGRAM_BINARY_RETRIEVABLE_HINT, GL_TRUE);

	glLinkProgram(program.id);

	if (!program.linkedSuccessfully()) {
#ifndef NDEBUG
		std::cout << "Error while linking." << std::endl;
#endif
		program.outputInfoLog(std::cerr);
		return false;
	}

	program.separable = separable;
	program.retrievable = retrievable;
	program.types = types;

	for (auto& shader : objects)
		glDetachShader(program.id, shader->id);
	return true;
}

Opt<ShaderProgram> ShaderBuilder::createProgram(bool separable, bool retrievable)
{
	auto program = std::shared_ptr<ShaderProgram>(new ShaderProgram);

	if(!linkProgram(*program, separable, retrievable)) {
		clear();
		return std::nullopt;
	}

	bindCommonUniformBlocks(*program);

	clear();
	return program;
}

Opt<TransformFeedbackShaderProgram>
ShaderBuilder::createTransformFeedbackProgram(
	PrimitiveType recordedPrimitive,
	std::vector<std::string> const& recordedAttributesNames,
	bool separable,
	bool retrievable)
{
	auto program = std::shared_ptr<TransformFeedbackShaderProgram>(
		new TransformFeedbackShaderProgram(recordedPrimitive, recordedAttributesNames)
	);

	if(!linkProgram(*program, separable, retrievable)) {
		clear();
		return std::nullopt;
	}

	bindCommonUniformBlocks(*program);

	clear();
	return program;
}

void ShaderBuilder::clear()
{
	objects.clear();
	types = 0;
}

static bool checkARBShadingLanguageInclude() {
	// https://registry.khronos.org/OpenGL/extensions/ARB/ARB_shading_language_include.txt
	if(!GLEW_ARB_shading_language_include)
		std::cerr << "Error: Your OpenGL implementation doesn't support the ARB_shading_language_include required by ShaderBuilder::loadModule.";
	return GLEW_ARB_shading_language_include;
}

#include "Shaders/ShaderSources.inl"

constexpr std::string_view getSource(CommonModuleSource source) {
	switch (source)
	{
	case RANDOM_GLSL_SOURCE:
		return Sources::RANDOM_GLSL;
	case LIGHT_CASTERS_GLSL_SOURCE:
		return Sources::LIGHT_CASTERS_GLSL;
	default:
		std::unreachable();
	}
}

bool ShaderBuilder::loadCommonModule(std::string const &virtual_filename, CommonModuleSource source) {
	if(!checkARBShadingLanguageInclude())
		return false;

	auto [it, success] = modulesLoaded.emplace(virtual_filename, virtual_filename);
	if(!success) {
		if(it->second == virtual_filename) {
			std::cout << virtual_filename << " was already loaded, ignoring..." << std::endl;
			return true;
		}
		std::cerr << "A module named " << virtual_filename << "already exists (file: " << it->second << ")." << std::endl;
		return false;
	}

	auto content = getSource(source);
	
	std::cout << "Loading module " << virtual_filename << "..." << std::endl;
	glNamedStringARB(GL_SHADER_INCLUDE_ARB, virtual_filename.size(), virtual_filename.data(), content.size(), content.data());
	return true;
}

bool ShaderBuilder::loadModule(std::string const &virtual_filename, std::filesystem::path const &path)
{
	if(!checkARBShadingLanguageInclude())
		return false;

	auto [it, success] = modulesLoaded.emplace(virtual_filename, path);
	if(!success) {
		if(it->second == path) {
			std::cout << path << " was already loaded with name " << virtual_filename << ", ignoring..." << std::endl;
			return true;
		}
		std::cerr << "A module named " << virtual_filename << "already exists (file: " << it->second << ")." << std::endl;
		return false;
	}

	auto content = readFile(path);
	if(!content) {
		std::cerr << "Unable to load module " << path << std::endl;
		modulesLoaded.erase(it);
		return false;
	}
	
	std::cout << "Loading module " << virtual_filename << "..." << std::endl;
	glNamedStringARB(GL_SHADER_INCLUDE_ARB, virtual_filename.size(), virtual_filename.data(), content.value().size(), content.value().data());
	return true;
}

} // namespace plp
