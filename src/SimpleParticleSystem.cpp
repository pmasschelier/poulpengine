// Project
#include "SimpleParticleSystem.hpp"
#include "Shaders/ShaderBuilder.hpp"

namespace plp {

void FireParticleSystem::setGeneratedPositionMinMax(const glm::vec3& generatedPositionMin, const glm::vec3& generatedPositionMax)
{
    generatedPositionMin_ = generatedPositionMin;
    generatedPositionRange_ = generatedPositionMax - generatedPositionMin;
	setParameter("generatedPositionMin", generatedPositionMin);
	setParameter("generatedPositionRange", generatedPositionRange_);
}

void FireParticleSystem::setGeneratedVelocityMinMax(const glm::vec3& generatedVelocityMin, const glm::vec3& generatedVelocityMax)
{
    generatedVelocityMin_ = generatedVelocityMin;
    generatedVelocityRange_ = generatedVelocityMax - generatedVelocityMin;
	setParameter("generatedVelocityMin", generatedVelocityMin_);
	setParameter("generatedVelocityRange", generatedVelocityRange_);
}

void FireParticleSystem::setGeneratedLifetimeMinMax(const float generatedLifetimeMin, const float generatedLifetimeMax)
{
    generatedLifetimeMin_ = generatedLifetimeMin;
    generatedLifetimeRange_ = generatedLifetimeMax - generatedLifetimeMin;
	setParameter("generatedLifetimeMin", generatedLifetimeMin_);
	setParameter("generatedLifetimeRange", generatedLifetimeRange_);
}

void FireParticleSystem::setGeneratedSizeMinMax(const float generatedSizeMin, const float generatedSizeMax)
{
    generatedSizeMin_ = generatedSizeMin;
    generatedSizeRange_ = generatedSizeMax - generatedSizeMin;
	setParameter("generatedSizeMin", generatedSizeMin_);
	setParameter("generatedSizeRange", generatedSizeRange_);
}

glm::vec3 FireParticleSystem::getParticlesColor() const
{
    return particlesColor_;
}

bool FireParticleSystem::initialize()
{
	init({
		maxParticleCount,
		{
			{ ShaderObject::VERTEX, "resources/shaders/fire/fire_update.vert" },
			{ ShaderObject::GEOMETRY, "resources/shaders/fire/fire_update.geom" }
		},
		{
			{ ShaderObject::VERTEX, "resources/shaders/fire/fire_render.vert" },
			{ ShaderObject::GEOMETRY, "resources/shaders/fire/fire_render.geom" },
			{ ShaderObject::FRAGMENT, "resources/shaders/fire/fire_render.frag" }
		},
		{
			{ Attribute::FLOAT, Attribute::VEC3, 2, "outVelocity", false },
			{ Attribute::FLOAT, Attribute::SCALAR, 3, "outLifetime", true },
			{ Attribute::FLOAT, Attribute::SCALAR, 4, "outSize", true },
		},
		{
			{ "generatedPositionMin", Attribute::FLOAT, Attribute::VEC3 },
			{ "generatedPositionRange", Attribute::FLOAT, Attribute::VEC3 },
			{ "generatedVelocityMin", Attribute::FLOAT, Attribute::VEC3 },
			{ "generatedVelocityRange", Attribute::FLOAT, Attribute::VEC3 },
			{ "generatedLifetimeMin", Attribute::FLOAT, Attribute::SCALAR },
			{ "generatedLifetimeRange", Attribute::FLOAT, Attribute::SCALAR },
			{ "generatedSizeMin", Attribute::FLOAT, Attribute::SCALAR },
			{ "generatedSizeRange", Attribute::FLOAT, Attribute::SCALAR },
		}
	});

	if(!texture.loadFromFile("resources/textures/particles/fire.bmp"))
		return false;

    return true;
}

void FireParticleSystem::prepareUpdateParticles(float elapsedTime)
{
    /* updateShader->setUniform("elapsedTime", elapsedTime);

	// Update remaining time to generate particles and then decide how many particles will be generated
    remainingTimeToGenerateSeconds_ -= elapsedTime;
    if (remainingTimeToGenerateSeconds_ <= 0.0f)
    {
        updateShader->setUniform("numParticlesToGenerate", numParticlesToGenerate_);
        updateShader->setUniform("initialRandomGeneratorSeed", generateRandomNumberGeneratorSeed());
        remainingTimeToGenerateSeconds_ += generateEverySeconds_;
    }
    else {
        updateShader->setUniform("numParticlesToGenerate", 0);
    } */
}

void FireParticleSystem::prepareRenderParticles()
{
	renderShader->setUniform("particlesColor", particlesColor_);
}

} // namespace plp