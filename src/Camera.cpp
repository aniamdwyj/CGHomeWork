#include "Camera.h"
#include <algorithm>

Camera::Camera(glm::vec3 position, glm::vec3 up, float yaw, float pitch)
    : m_position(position)
    , m_front(glm::vec3(0.0f, 0.0f, -1.0f))
    , m_worldUp(up)
    , m_yaw(yaw)
    , m_pitch(pitch)
    , m_movementSpeed(2.5f)
    , m_mouseSensitivity(0.1f)
    , m_fov(45.0f)
    , m_nearPlane(0.1f)
    , m_farPlane(1000.0f)
    , m_mode(CameraMode::FirstPerson)
    , m_orbitTarget(glm::vec3(0.0f))
    , m_orbitDistance(5.0f)
{
    UpdateCameraVectors();
}

glm::mat4 Camera::GetViewMatrix() const {
    if (m_mode == CameraMode::Orbit) {
        return glm::lookAt(m_position, m_orbitTarget, m_up);
    } else {
        return glm::lookAt(m_position, m_position + m_front, m_up);
    }
}

glm::mat4 Camera::GetProjectionMatrix(float aspectRatio) const {
    return glm::perspective(glm::radians(m_fov), aspectRatio, m_nearPlane, m_farPlane);
}

void Camera::SetPosition(const glm::vec3& position) {
    m_position = position;
    if (m_mode == CameraMode::Orbit) {
        UpdateCameraVectors();
    }
}

void Camera::SetYaw(float yaw) {
    m_yaw = yaw;
    UpdateCameraVectors();
}

void Camera::SetPitch(float pitch) {
    m_pitch = pitch;
    // 限制pitch范围
    if (m_pitch > 89.0f) m_pitch = 89.0f;
    if (m_pitch < -89.0f) m_pitch = -89.0f;
    UpdateCameraVectors();
}

void Camera::SetFOV(float fov) {
    m_fov = fov;
    if (m_fov < 1.0f) m_fov = 1.0f;
    if (m_fov > 120.0f) m_fov = 120.0f;
}

void Camera::SetNearPlane(float nearPlane) {
    m_nearPlane = nearPlane;
}

void Camera::SetFarPlane(float farPlane) {
    m_farPlane = farPlane;
}

void Camera::ProcessKeyboard(int direction, float deltaTime) {
    float velocity = m_movementSpeed * deltaTime;
    
    if (m_mode == CameraMode::Orbit) {
        // Orbit模式下键盘控制距离和旋转
        switch (direction) {
            case 0: // forward - 靠近目标
                m_orbitDistance = std::max(0.1f, m_orbitDistance - velocity);
                break;
            case 1: // backward - 远离目标
                m_orbitDistance += velocity;
                break;
        }
        // 更新位置以保持距离
        glm::vec3 direction = glm::normalize(m_position - m_orbitTarget);
        m_position = m_orbitTarget + direction * m_orbitDistance;
    } else {
        // FirstPerson模式
        switch (direction) {
            case 0: // forward
                m_position += m_front * velocity;
                break;
            case 1: // backward
                m_position -= m_front * velocity;
                break;
            case 2: // left
                m_position -= m_right * velocity;
                break;
            case 3: // right
                m_position += m_right * velocity;
                break;
            case 4: // up
                m_position += m_up * velocity;
                break;
            case 5: // down
                m_position -= m_up * velocity;
                break;
        }
    }
}

void Camera::ProcessMouseMovement(float xoffset, float yoffset, bool constrainPitch) {
    xoffset *= m_mouseSensitivity;
    yoffset *= m_mouseSensitivity;

    if (m_mode == CameraMode::Orbit) {
        ProcessOrbitRotation(xoffset, yoffset);
    } else {
        m_yaw += xoffset;
        m_pitch += yoffset;

        if (constrainPitch) {
            if (m_pitch > 89.0f) m_pitch = 89.0f;
            if (m_pitch < -89.0f) m_pitch = -89.0f;
        }

        UpdateCameraVectors();
    }
}

void Camera::ProcessMouseScroll(float yoffset) {
    m_fov -= yoffset;
    if (m_fov < 1.0f) m_fov = 1.0f;
    if (m_fov > 120.0f) m_fov = 120.0f;
}

void Camera::SetMode(CameraMode mode) {
    m_mode = mode;
    if (mode == CameraMode::Orbit) {
        // 切换到Orbit模式时，计算初始距离和角度
        glm::vec3 direction = m_position - m_orbitTarget;
        m_orbitDistance = glm::length(direction);
        UpdateCameraVectors();
    }
}

void Camera::SetOrbitTarget(const glm::vec3& target) {
    m_orbitTarget = target;
    if (m_mode == CameraMode::Orbit) {
        glm::vec3 direction = glm::normalize(m_position - m_orbitTarget);
        m_position = m_orbitTarget + direction * m_orbitDistance;
        UpdateCameraVectors();
    }
}

void Camera::SetOrbitDistance(float distance) {
    m_orbitDistance = std::max(0.1f, distance);
    if (m_mode == CameraMode::Orbit) {
        glm::vec3 direction = glm::normalize(m_position - m_orbitTarget);
        m_position = m_orbitTarget + direction * m_orbitDistance;
    }
}

void Camera::ProcessOrbitRotation(float deltaX, float deltaY) {
    // 更新yaw和pitch
    m_yaw += deltaX;
    m_pitch += deltaY;

    // 限制pitch
    if (m_pitch > 89.0f) m_pitch = 89.0f;
    if (m_pitch < -89.0f) m_pitch = -89.0f;

    // 计算球坐标
    float radius = m_orbitDistance;
    float x = radius * cos(glm::radians(m_pitch)) * cos(glm::radians(m_yaw));
    float y = radius * sin(glm::radians(m_pitch));
    float z = radius * cos(glm::radians(m_pitch)) * sin(glm::radians(m_yaw));

    m_position = m_orbitTarget + glm::vec3(x, y, z);
    UpdateCameraVectors();
}

void Camera::UpdateCameraVectors() {
    // 计算新的front向量
    glm::vec3 front;
    front.x = cos(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
    front.y = sin(glm::radians(m_pitch));
    front.z = sin(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
    m_front = glm::normalize(front);

    // 重新计算right和up向量
    m_right = glm::normalize(glm::cross(m_front, m_worldUp));
    m_up = glm::normalize(glm::cross(m_right, m_front));
}






