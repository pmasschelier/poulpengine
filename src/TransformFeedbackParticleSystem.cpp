// STL
#include <algorithm>
#include <iostream>
#include <random>

// GLM
#include <glm/gtc/matrix_transform.hpp>

// Project
#include "TransformFeedbackParticleSystem.hpp"
#include "Textures/TextureBinder.hpp"
#include "Enabler.hpp"

namespace plp
{

TransformFeedbackParticleSystem::TransformFeedbackParticleSystem() :
	updateVAO(RawModel(1, POINTS), RawModel(0, POINTS)),
	renderVAO(RawModel(1, POINTS), RawModel(0, POINTS))
{
}

void TransformFeedbackParticleSystem::swapBuffers()
{
	std::swap(buffers.first, buffers.second);
	std::swap(renderVAO.first, renderVAO.second);
	std::swap(updateVAO.first, updateVAO.second);
}

bool TransformFeedbackParticleSystem::init(TransformFeedbackParticleSystemInitialParameters const &params)
{
	maxParticleCount = params.maxParticleCount;

	if(!ShaderBuilder::loadModule("/common/random.glsl", "resources/shaders/common/random.glsl"))
		return false;

	ShaderBuilder builder;

	for(auto& object : params.updateShaderPaths)
		builder.addFile(object.first, object.second);

	
	std::vector<RecordedAttribute> recordedAttributes = {
		{ Attribute::INT, 1, 0, "outType", false },
		{ Attribute::FLOAT, 3, 1, "outPosition", true }
	};
	std::copy(params.recordedVariables.begin(), params.recordedVariables.end(), std::back_insert_iterator(recordedAttributes));
	
	std::vector<std::string> recordedNames;
	for(auto& var: recordedAttributes) {
		updateAttribute.push_back(var);
		recordedNames.push_back(var.name);
		if(var.neededForRendering)
			renderAttribute.push_back(var);
		else
			renderAttribute.emplace_back(var.type, var.width, Attribute::DUMMY);
	}
	
    // If the initialization of shaders and recorded variables fails, don't continue
	auto update = builder.createTransformFeedbackProgram(POINTS, recordedNames);
    if (!update) {
		std::cerr << "Error: The UPDATE shader program of the particle system couldn't be loaded." << std::endl;
        return false;
	}
	updateShader = update.value();

	for(auto& object : params.renderShaderPaths)
		builder.addFile(object.first, object.second);
	
	auto render = builder.createProgram();
    if (!render) {
		std::cerr << "Error: The RENDER shader program of the particle system couldn't be loaded." << std::endl;
        return false;
	}
	renderShader = render.value();

    // Now that all went through just fine, let's generate all necessary OpenGL objects
    generateOpenGLObjects();
    status = INITIALIZED;

    return true;
}

void TransformFeedbackParticleSystem::renderParticles(Camera const& camera)
{
    // Can't render if system is not initialized
    if (status == UNINITIALIZED)
        return;

    // Prepare rendering and then render from index 1 (at index 0, there is always generator)
    prepareRenderParticles();

	TextureBinder texture_binder(texture);

	const auto billboardVectors = camera.computeBillboardingVectors();
	renderShader->setUniform("billboardHorizontalVector", billboardVectors.first);
	renderShader->setUniform("billboardVerticalVector", billboardVectors.second);

	Enabler enabler(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glDepthMask(GL_FALSE);

	renderShader->bind([this]() { 
		renderVAO.first.draw(updateShader->getTransformFeedBackObject());
	});

    glDepthMask(GL_TRUE);
	status = RENDERED;
}

void TransformFeedbackParticleSystem::updateParticles(const float deltaTime)
{
	// Can't render if system is not initialized
	if (status == UNINITIALIZED)
		return;

	// Prepare update of particles
	prepareUpdateParticles(deltaTime);

	updateShader->getTransformFeedBackObject().setBuffer(buffers.second);

	// Update particles with special update shader program and also observe how many particles have been written
	// Discard rasterization - we don't want to render this, it's only about updating
	Enabler enabler(GL_RASTERIZER_DISCARD);
	
	updateShader->bind([this]() {
		if(status == INITIALIZED)
			updateVAO.first.draw();
		else
			updateVAO.first.draw(updateShader->getTransformFeedBackObject());
	});

	// Swap read / write buffers for the next frame
	swapBuffers();
	status = UPDATED;
}

std::size_t TransformFeedbackParticleSystem::getMaxParticleCount() const
{
    return maxParticleCount;
}

std::size_t TransformFeedbackParticleSystem::getNbParticles() const
{
    return nbParticles;
}

glm::vec3 TransformFeedbackParticleSystem::generateRandomNumberGeneratorSeed()
{
    static std::random_device rd;
    static std::mt19937 generator(rd());
    std::uniform_real_distribution<float> seedDistribution(-10.0f, 10.0f);

    return glm::vec3(seedDistribution(generator), seedDistribution(generator), seedDistribution(generator));
}

void TransformFeedbackParticleSystem::generateOpenGLObjects()
{
    // Gather some constants
    const auto particleByteSize = Attribute::computeStride(updateAttribute.begin(), updateAttribute.end());
    GLsizeiptr bufferByteSize = particleByteSize * maxParticleCount;
    const int32_t initialGeneratorType = PARTICLE_TYPE_GENERATOR;

	buffers.first = std::make_shared<StaticBufferStorage<>>(std::span(&initialGeneratorType, 1), bufferByteSize);
	buffers.second = std::make_shared<StaticBufferStorage<>>(bufferByteSize);

	constexpr auto BINDING_INDEX = 0;
	renderVAO.first.addBuffer(*buffers.first, BINDING_INDEX, renderAttribute);
	renderVAO.second.addBuffer(*buffers.second, BINDING_INDEX, renderAttribute);

	updateVAO.first.addBuffer(*buffers.first, BINDING_INDEX, updateAttribute);
	updateVAO.second.addBuffer(*buffers.second, BINDING_INDEX, updateAttribute);
}

} // namespace plp