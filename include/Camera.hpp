#ifndef CAMERA_HPP
#define CAMERA_HPP

#include "MappedBufferStorage.hpp"

#include <glm/glm.hpp>

namespace plp {

struct CameraUniformData {
	glm::mat4 projection;
	glm::mat4 view;
	glm::mat4 projectionView;
	glm::mat4 inverseTransposedView;
	glm::vec3 position;
	float pad1;
	glm::vec3 billboardHorizontalVector;
	float pad2;
	glm::vec3 billboardVerticalVector;
	float pad3;
	
	struct Frustum {
		glm::vec4 topPlane;
		glm::vec4 bottomPlane;

		glm::vec4 rightPlane;
		glm::vec4 leftPlane;
		
		glm::vec4 farPlane;
		glm::vec4 nearPlane;
	} frustum;
};

class Camera
{
public:

	enum Movement {
		LEFT = 1 << 0,
		RIGHT = 1 << 1,
		UP = 1 << 2,
		DOWN = 1 << 3,
		FORWARD = 1 << 4,
		BACKWARD = 1 << 5
	};

	explicit Camera(
		glm::vec3 const& position = glm::vec3(0, 0, 0), 
        float horizontalAngle = 0.f,
        float verticalAngle = 0.f,
        float ratio = 4.0f / 3.0f,
        float FoV = 45.f,
        float speed = 3.f,
        float mouseSpeed = 0.002f,
        float nearClipping = 0.1f, 
        float farClipping = 100.0f
	);

    // glm::mat4 update(Input const& in, sf::Time const& elapsedTime);

    glm::mat4 setPosition(glm::vec3 const& position);
	[[nodiscard]] glm::vec3 getPosition() const;

	[[nodiscard]] glm::vec3 getDirection() const;
	[[nodiscard]] glm::quat getRotation() const;

	glm::mat4 move(glm::vec3 const &displacement);
	glm::mat4 move(Movement movement, float elapsedTimeSec);

	glm::mat4 moveView(glm::vec2 const& euler);
	// glm::mat4 moveView(glm::vec2 const mouseDisplacement, float elapsedTimeSec);

	glm::mat4 setTarget(glm::vec3 const &target);

	glm::mat4 setFov(float FoV);
	[[nodiscard]] float getFov() const;

	void setSpeed(float speed);
	[[nodiscard]] float getSpeed() const;

	void setMouseSpeed(float mouseSpeed);
	[[nodiscard]] float getMouseSpeed() const;

	glm::mat4 setRatio(float ratio);
	[[nodiscard]] float getRatio() const;

	glm::mat4 setNearClipping(float near);
	[[nodiscard]] float getNearClipping() const;

	glm::mat4 setFarClipping(float far);
	[[nodiscard]] float getFarClipping() const;

	[[nodiscard]] glm::mat4 getViewMatrix() const;
	[[nodiscard]] glm::mat4 getProjectionMatrix() const;
	[[nodiscard]] glm::mat4 getProjectionViewMatrix() const;

	[[nodiscard]] std::pair<glm::vec3, glm::vec3> computeBillboardingVectors() const;

	void copyFrustum(Camera const &other);

	void activate() const;

	void update();

private:

	[[nodiscard]] CameraUniformData::Frustum computeFrustum() const;

	void updateProjection();
	void updateView();
	glm::mat4 computeProjection();
	glm::mat4 computeView();
	void updateDirectionRightUp();

	glm::mat4 projection;
	glm::mat4 view;
	glm::mat4 projectionView;
	glm::vec3 position;

	glm::vec3 m_direction;
	glm::vec3 m_right;
	glm::vec3 m_up;
	// horizontal angle = 0.f => look towards +z
	float m_horizontalAngle = 3.14f;
	// vertical angle = 0.f -> look on the horizon
	float m_verticalAngle;
	float m_FOV;

	float m_speed;		// unit/s
	float m_mouseSpeed; // = 0.005f

	float m_ratio;
	float m_nearClipping, m_farClipping;

	bool shouldUpdateProjection = false;
	bool shouldUpdateView = false;

	using CameraUniformBlock = MappedBufferStorage<CameraUniformData, BUFFER_WRITE_COHERENT>;
	CameraUniformBlock ubo;
	// const CameraUniformBlock::MappedPtr& mappedUBO;
};

}

#endif

