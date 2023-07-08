#include "Camera.hpp"
#include "ShaderProgram.hpp"

namespace plp {

using namespace std::numbers;

constexpr GLbitfield 
	mapping_flags = GL_MAP_WRITE_BIT | GL_MAP_READ_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT,
	storage_flags = GL_DYNAMIC_STORAGE_BIT | mapping_flags;

Camera::Camera(glm::vec3 const& pos, float horizontalAngle, float verticalAngle, float ratio, float FoV, float speed, float mouseSpeed, float nearClipping, float farClipping) :
    m_direction(cos(verticalAngle) * sin(horizontalAngle), sin(verticalAngle), cos(verticalAngle) * cos(horizontalAngle)),
    m_right(sin(horizontalAngle - 3.14f/2.0f), 0, cos(horizontalAngle - 3.14f/2.0f)),
    m_up(glm::cross(m_right, m_direction)),
    m_horizontalAngle(horizontalAngle),
    m_verticalAngle(verticalAngle),
    m_FOV(FoV),
    m_speed(speed),
    m_mouseSpeed(mouseSpeed),
    m_ratio(ratio),
    m_nearClipping(nearClipping),
    m_farClipping(farClipping)
{
	position = pos;
	projection = glm::perspective(glm::radians(m_FOV), m_ratio, m_nearClipping, m_farClipping);
	view = glm::lookAt(position, position+m_direction, m_up);
	projectionView = projection * view;

	glCreateBuffers(1, &m_UBO);
	glNamedBufferStorage(m_UBO, sizeof(CameraUniformData), nullptr, storage_flags);
	glBindBufferBase(GL_UNIFORM_BUFFER, ShaderProgram::CAMERA, m_UBO);

	mappedUBO = reinterpret_cast<CameraUniformData*>(glMapNamedBuffer(m_UBO, GL_WRITE_ONLY));
	mappedUBO->position = position;
	mappedUBO->projection = projection;
	mappedUBO->view = view;
	mappedUBO->projectionView = projectionView;
}

Camera::~Camera() {
	glUnmapNamedBuffer(m_UBO);
	glDeleteBuffers(1, &m_UBO);
}

glm::mat4 Camera::updateProjection()
{
    mappedUBO->projection = projection = glm::perspective(glm::radians(m_FOV), m_ratio, m_nearClipping, m_farClipping);
    mappedUBO->projectionView = projectionView = projection * view;
    return projectionView;
}

glm::mat4 Camera::updateView()
{
    mappedUBO->view = view = glm::lookAt(position, position+m_direction, glm::vec3(0.f, 1.f, 0.f));
    mappedUBO->projectionView = projectionView = projection * view;
    return projectionView;
}

void Camera::updateDirectionRightUp()
{
    m_direction = glm::vec3(
		cos(m_verticalAngle) * sin(m_horizontalAngle),
		sin(m_verticalAngle),
		cos(m_verticalAngle) * cos(m_horizontalAngle)
	);
    
    m_right = glm::vec3(
        sin(m_horizontalAngle - pi/2.0f),
        0,
        cos(m_horizontalAngle - pi/2.0f)
    );

    m_up = glm::cross( m_right, m_direction );
}

/*
glm::mat4 Camera::update(Input const& in, sf::Time const& elapsedTime)
{
    bool viewChanged(false);

    if(in.mouseMoved())
    {
        m_horizontalAngle -= m_mouseSpeed * elapsedTime.asSeconds() * in.getMouseRel().x;
        m_verticalAngle   -= m_mouseSpeed * elapsedTime.asSeconds() * in.getMouseRel().y;

        const float lim_angle = 19./40.*pi;
        if(m_verticalAngle < -lim_angle) m_verticalAngle = -lim_angle;
        if(m_verticalAngle > lim_angle) m_verticalAngle = lim_angle;

        updateDirectionRightUp();

        viewChanged = true;
    }

    if(in.getKey(sf::Keyboard::Up)) {
        position += m_speed * elapsedTime.asSeconds() * m_direction;
        viewChanged = true;
    }
    if(in.getKey(sf::Keyboard::Down)) {
        position -= m_speed * elapsedTime.asSeconds() * m_direction;
        viewChanged = true;
    }
    if(in.getKey(sf::Keyboard::Right)) {
        position += m_speed * elapsedTime.asSeconds() * m_right;
        viewChanged = true;
    }
    if(in.getKey(sf::Keyboard::Left)) {
        position -= m_speed * elapsedTime.asSeconds() * m_right;
        viewChanged = true;
    }

    if(viewChanged) 
        updateView();
    
    return projectionView;
}
*/

glm::mat4 Camera::setPosition(glm::vec3 const& pos) {
    mappedUBO->position = position = pos;
    return updateView();
}

glm::vec3 Camera::getPosition() const {
    return position;
}

glm::mat4 Camera::move(glm::vec3 const& displacement) {
    return setPosition(position + displacement);
}

glm::mat4 Camera::move(Movement movement, float elaspedTimeSec) {
	glm::vec3 displacement;
	if(movement & LEFT)		displacement -= m_right 	* m_speed * elaspedTimeSec;
	if(movement & RIGHT) 	displacement += m_right 	* m_speed * elaspedTimeSec;
	if(movement & UP) 		displacement += m_up 		* m_speed * elaspedTimeSec;
	if(movement & DOWN) 	displacement -= m_up 		* m_speed * elaspedTimeSec;
	if(movement & FORWARD) 	displacement += m_direction * m_speed * elaspedTimeSec;
	if(movement & BACKWARD) displacement -= m_direction * m_speed * elaspedTimeSec;
	return move(displacement);
}

glm::mat4 Camera::moveView(glm::vec2 const& euler)
{
	m_horizontalAngle -= euler.x;
	m_verticalAngle   += euler.y;

	const float lim_angle = 19./40.*pi;
	if(m_verticalAngle < -lim_angle) m_verticalAngle = -lim_angle;
	if(m_verticalAngle > lim_angle) m_verticalAngle = lim_angle;

	updateDirectionRightUp();
	return updateView();
}

glm::mat4 Camera::moveView(glm::vec2 const mouseDisplacement, float elaspedTimeSec)
{
	return moveView(mouseDisplacement * m_mouseSpeed * elaspedTimeSec);
}

glm::mat4 Camera::setTarget(glm::vec3 const& target) {
    m_direction = target - position;
    float norm = glm::length(m_direction);
    m_verticalAngle = asin(m_direction.y/norm);
	float norm2 = glm::length(glm::vec2(m_direction.x, m_direction.z));
    m_horizontalAngle = acos(m_direction.z/norm2);
    if(m_direction.x < 0)
        m_horizontalAngle = -m_horizontalAngle;
    updateDirectionRightUp();
    return updateView();
}

glm::mat4 Camera::setFov(float FoV) {
    m_FOV = FoV;
    return updateProjection();
}

float Camera::getFov() const {
    return m_FOV;
}

void Camera::setSpeed(float speed) {
    m_speed = speed;
}

float Camera::getSpeed() const {
    return m_speed;
}

void Camera::setMouseSpeed(float mouseSpeed) {
    m_mouseSpeed = mouseSpeed;
}

float Camera::getMouseSpeed() const {
    return m_mouseSpeed;
}

glm::mat4 Camera::setRatio(float ratio) {
    m_ratio = ratio;
    return updateProjection();
}

float Camera::getRatio() const {
    return m_ratio;
}

glm::mat4 Camera::setNearClipping(float nearClipping) {
    m_nearClipping = nearClipping;
    return updateProjection();
}

float Camera::getNearClipping() const {
    return m_nearClipping;
}

glm::mat4 Camera::setFarClipping(float farClipping) {
    m_farClipping = farClipping;
    return updateProjection();
}

float Camera::getFarClipping() const
{
    return m_farClipping;
}

glm::mat4 Camera::getViewMatrix() const {
    return view;
}

glm::mat4 Camera::getProjectionMatrix() const {
    return projection;
}

glm::mat4 Camera::getProjectionViewMatrix() const {
    return projectionView;
}

}