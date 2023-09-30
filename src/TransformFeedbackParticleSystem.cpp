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

TransformFeedbackParticleSystem::TransformFeedbackParticleSystem(const int maxParticles)
    : nbMaxParticles(maxParticles)
{
}

TransformFeedbackParticleSystem::~TransformFeedbackParticleSystem()
{
    releaseParticleSystem();
}

bool TransformFeedbackParticleSystem::initialize()
{
    // If the initialization went successfully in the past, just return true
    if (isInitialized_) {
        return true;
    }

    // Add two default recorded attributes
    addRecordedInt("outType", false);
    addRecordedVec3("outPosition");

    // If the initialization of shaders and recorded variables fails, don't continue
    if (!initializeShadersAndRecordedVariables())
        return false;

    // Now that all went through just fine, let's generate all necessary OpenGL objects
    generateOpenGLObjects();
    isInitialized_ = true;

    return true;
}

void TransformFeedbackParticleSystem::renderParticles(Camera const& camera)
{
    // Can't render if system is not initialized
    if (!isInitialized_)
        return;

    // Prepare rendering and then render from index 1 (at index 0, there is always generator)
    prepareRenderParticles();

	TextureBinder texture_binder(texture);
	Binder shader_binder(renderShader);

	const auto billboardVectors = camera.computeBillboardingVectors();
	renderShader.setUniform("billboardHorizontalVector", billboardVectors.first);
	renderShader.setUniform("billboardVerticalVector", billboardVectors.second);

	Enabler enabler(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glDepthMask(GL_FALSE);

    glBindVertexArray(renderVAOs[readBufferIndex_]);
    glDrawArrays(GL_POINTS, 1, nbParticles - 1);

    glDepthMask(GL_TRUE);
}

void TransformFeedbackParticleSystem::updateParticles(const float deltaTime)
{
	// Can't render if system is not initialized
	if (!isInitialized_) {
		return;
	}

	// Calculate write buffer index
	const auto writeBufferIndex = 1 - readBufferIndex_;

	// Prepare update of particles
	prepareUpdateParticles(deltaTime);

	Binder b_shader(updateShader);

	// Bind transform feedback object, VAO for updating particles and tell OpenGL where to store recorded data
	Binder b_transform_feedback(transformFeedback);

	glBindVertexArray(updateVAOs[readBufferIndex_]);
	transformFeedback.bindBufferBase(0, particlesVBOs[writeBufferIndex]);

	// Update particles with special update shader program and also observe how many particles have been written
	// Discard rasterization - we don't want to render this, it's only about updating
	Enabler enabler(GL_RASTERIZER_DISCARD);
	
	nbParticles = transformFeedback.record(GL_POINTS, true, [this]() { 
		glDrawArrays(GL_POINTS, 0, nbParticles);
	});

	// Swap read / write buffers for the next frame
	readBufferIndex_ = writeBufferIndex;
}

int TransformFeedbackParticleSystem::getNumMaxParticlesInBuffer() const
{
    return nbMaxParticles;
}

int TransformFeedbackParticleSystem::getNumParticles() const
{
    return nbParticles;
}

void TransformFeedbackParticleSystem::releaseParticleSystem()
{
    // Don't release anything if the system was not initialized
    if (!isInitialized_) {
        return;
    }

    // Delete all allocated OpenGL objects
    glDeleteVertexArrays(2, renderVAOs);
    glDeleteVertexArrays(2, updateVAOs);

    std::cout << "Deleting VBOs for particle system with IDs [" << particlesVBOs[0] << ", " << particlesVBOs[1] << "]" << std::endl;
    glDeleteBuffers(2, particlesVBOs);

    recordedVariables.clear();
    isInitialized_ = false;
}

void TransformFeedbackParticleSystem::addRecordedInt(const std::string& name, bool neededForRendering)
{
    recordedVariables.push_back(RecordedVariable{ name, GL_INT, 1, neededForRendering });
}

void TransformFeedbackParticleSystem::addRecordedFloat(const std::string& name, bool neededForRendering)
{
    recordedVariables.push_back(RecordedVariable{ name, GL_FLOAT, 1, neededForRendering });
}

void TransformFeedbackParticleSystem::addRecordedVec3(const std::string& name, bool neededForRendering)
{
    recordedVariables.push_back(RecordedVariable{ name, GL_FLOAT, 3, neededForRendering });
}

glm::vec3 TransformFeedbackParticleSystem::generateRandomNumberGeneratorSeed()
{
    static std::random_device rd;
    static std::mt19937 generator(rd());
    std::uniform_real_distribution<float> seedDistribution(-10.0f, 10.0f);

    return glm::vec3(seedDistribution(generator), seedDistribution(generator), seedDistribution(generator));
}

std::vector<std::string> TransformFeedbackParticleSystem::getRecordedVariablesNames() const
{
    std::vector<std::string> recordedVarNames;

	std::transform(recordedVariables.cbegin(), recordedVariables.cend(),
		std::back_inserter(recordedVarNames), [](RecordedVariable const& var) { return var.name; }
	);

    return recordedVarNames;
}

GLsizei TransformFeedbackParticleSystem::computeParticleByteSize() const
{
    GLsizei particleByteSize = 0;
    for (const auto& var : recordedVariables) {
        particleByteSize += var.getByteSize();
    }

    return particleByteSize;
}

GLsizei TransformFeedbackParticleSystem::RecordedVariable::getByteSize() const
{
    if (type == GL_INT) {
        return count * sizeof(int32_t);
    }
    else if (type == GL_FLOAT) {
        return count * sizeof(float);
    }

    throw std::runtime_error("Unsupported GL data type for transform feedback particle system!");
}

void TransformFeedbackParticleSystem::enableAndSetupRecordedVariable(GLuint vao, GLuint index, GLsizei stride, GLsizeiptr byteOffset) const
{
	glEnableVertexArrayAttrib(vao, index);
	const auto glType = recordedVariables[index].type;
    if (glType == GL_INT)
		glVertexArrayAttribIFormat(vao, index, recordedVariables[index].count, glType, byteOffset);
    else
		glVertexArrayAttribFormat(vao, index, recordedVariables[index].count, glType, GL_FALSE, byteOffset);
	glVertexArrayAttribBinding(vao, index, 0);
}

void TransformFeedbackParticleSystem::generateOpenGLObjects()
{
    // Gather some constants
    const auto particleByteSize = computeParticleByteSize();
    GLsizeiptr bufferByteSize = particleByteSize * nbMaxParticles;
    const int32_t initialGeneratorType = PARTICLE_TYPE_GENERATOR;

    // Generate two VBOs - one serves as source of data (read buffer) and one is written to (write buffer)
    glCreateBuffers(2, particlesVBOs);

	// Initialize first (read buffer) with one particle that is a generator
    glNamedBufferData(particlesVBOs[0], bufferByteSize, NULL, GL_DYNAMIC_DRAW);
    glNamedBufferSubData(particlesVBOs[0], 0, sizeof(int32_t), &initialGeneratorType);

	glNamedBufferData(particlesVBOs[1], bufferByteSize, NULL, GL_DYNAMIC_DRAW);

    std::cout << "Created VBOs for particle system with IDs [" << particlesVBOs[0] << ", " << particlesVBOs[1]
    << "] and size " << bufferByteSize << std::endl;

    // Set up VAOs for updating of particles
    glCreateVertexArrays(2, updateVAOs);
    for (auto i = 0; i < 2; i++)
    {
		constexpr auto BINDING_INDEX = 0, OFFSET = 0;
		glVertexArrayVertexBuffer(updateVAOs[i], BINDING_INDEX, particlesVBOs[i], OFFSET, particleByteSize);

        GLsizeiptr byteOffset = 0;
        for (size_t j = 0; j < recordedVariables.size(); j++)
        {
			enableAndSetupRecordedVariable(updateVAOs[i], j, particleByteSize, byteOffset);
            byteOffset += recordedVariables[j].getByteSize();
        }
    }

    // Set up VAOs for rendering of particles
    glCreateVertexArrays(2, renderVAOs);
    for (auto i = 0; i < 2; i++)
    {
		constexpr auto BINDING_INDEX = 0, OFFSET = 0;
		glVertexArrayVertexBuffer(renderVAOs[i], BINDING_INDEX, particlesVBOs[i], OFFSET, particleByteSize);

        GLsizeiptr byteOffset = 0;
        for (size_t j = 0; j < recordedVariables.size(); j++)
        {
            // Enable vertex attribute only if it's needed for rendering
            // Some properties (like type of particle or velocity might not be needed)
            if (recordedVariables[j].neededForRendering)
				enableAndSetupRecordedVariable(renderVAOs[i], j, particleByteSize, byteOffset);

            byteOffset += recordedVariables[j].getByteSize();
        }
    }

    // Initialize read buffer index and initial number of particles
    readBufferIndex_ = 0;
    nbParticles = 1;
}

} // namespace plp