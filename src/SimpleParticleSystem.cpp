// Project
#include "SimpleParticleSystem.hpp"

namespace plp {

FireParticleSystem::FireParticleSystem(const int numMaxParticlesInBuffer)
    : TransformFeedbackParticleSystem(numMaxParticlesInBuffer)
{
}

void FireParticleSystem::setParticlesColor(const glm::vec3& particlesColor)
{
    particlesColor_ = particlesColor;
}

void FireParticleSystem::setGeneratedPositionMinMax(const glm::vec3& generatedPositionMin, const glm::vec3& generatedPositionMax)
{
    generatedPositionMin_ = generatedPositionMin;
    generatedPositionRange_ = generatedPositionMax - generatedPositionMin;
}

void FireParticleSystem::setGeneratedVelocityMinMax(const glm::vec3& generatedVelocityMin, const glm::vec3& generatedVelocityMax)
{
    generatedVelocityMin_ = generatedVelocityMin;
    generatedVelocityRange_ = generatedVelocityMax - generatedVelocityMin;
}

void FireParticleSystem::setGeneratedLifetimeMinMax(const float generatedLifetimeMin, const float generatedLifetimeMax)
{
    generatedLifetimeMin_ = generatedLifetimeMin;
    generatedLifetimeRange_ = generatedLifetimeMax - generatedLifetimeMin;
}

void FireParticleSystem::setGeneratedSizeMinMax(const float generatedSizeMin, const float generatedSizeMax)
{
    generatedSizeMin_ = generatedSizeMin;
    generatedSizeRange_ = generatedSizeMax - generatedSizeMin;
}

void FireParticleSystem::setGeneratedAmount(int numParticlesToGenerate, float generateEverySeconds)
{
    numParticlesToGenerate_ = numParticlesToGenerate;
    generateEverySeconds_ = generateEverySeconds;
}

glm::vec3 FireParticleSystem::getParticlesColor() const
{
    return particlesColor_;
}

bool FireParticleSystem::initializeShadersAndRecordedVariables()
{
	// Record velocity, lifetime and size
    addRecordedVec3("outVelocity", false);
    addRecordedFloat("outLifetime");
    addRecordedFloat("outSize");

	loadFileFromDisk("resources/shaders/common/random.glsl", "/common/random.glsl");

	updateShader.create();
	updateShader.addFile("resources/shaders/fire/fire_update.vert", GL_VERTEX_SHADER);
	updateShader.addFile("resources/shaders/fire/fire_update.geom", GL_GEOMETRY_SHADER);

	updateShader.setTransformFeedbackRecordedVariables(getRecordedVariablesNames());
	if(!updateShader.load())
		return false;
	
	renderShader.create();
	renderShader.addFile("resources/shaders/fire/fire_render.vert", GL_VERTEX_SHADER);
	renderShader.addFile("resources/shaders/fire/fire_render.geom", GL_GEOMETRY_SHADER);
	renderShader.addFile("resources/shaders/fire/fire_render.frag", GL_FRAGMENT_SHADER);

	if(!renderShader.load())
		return false;

	if(!texture.loadFromFile("resources/textures/particles/fire.bmp"))
		return false;

    return true;
}

void FireParticleSystem::prepareUpdateParticles(float elapsedTime)
{
    updateShader.setUniform("elapsedTime", elapsedTime);
	
	updateShader.setUniform("generatedPositionMin", generatedPositionMin_);
	updateShader.setUniform("generatedPositionRange", generatedPositionRange_);
	
	updateShader.setUniform("generatedVelocityMin", generatedVelocityMin_);
	updateShader.setUniform("generatedVelocityRange", generatedVelocityRange_);
	
	updateShader.setUniform("generatedLifetimeMin", generatedLifetimeMin_);
	updateShader.setUniform("generatedLifetimeRange", generatedLifetimeRange_);
	
	updateShader.setUniform("generatedSizeMin", generatedSizeMin_);
	updateShader.setUniform("generatedSizeRange", generatedSizeRange_);

	// Update remaining time to generate particles and then decide how many particles will be generated
    remainingTimeToGenerateSeconds_ -= elapsedTime;
    if (remainingTimeToGenerateSeconds_ <= 0.0f)
    {
        updateShader.setUniform("numParticlesToGenerate", numParticlesToGenerate_);
        updateShader.setUniform("initialRandomGeneratorSeed", generateRandomNumberGeneratorSeed());
        remainingTimeToGenerateSeconds_ += generateEverySeconds_;
    }
    else {
        updateShader.setUniform("numParticlesToGenerate", 0);
    }
}

void FireParticleSystem::prepareRenderParticles()
{
	renderShader.setUniform("particlesColor", particlesColor_);
}

} // namespace plp