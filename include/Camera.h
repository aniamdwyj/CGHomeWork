#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

enum class CameraMode {
    FirstPerson,
    Orbit
};

class Camera {
public:
    Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 5.0f),
           glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f),
           float yaw = -90.0f,
           float pitch = 0.0f);

    // 矩阵获取
    glm::mat4 GetViewMatrix() const;
    glm::mat4 GetProjectionMatrix(float aspectRatio) const;

    // 相机参数
    glm::vec3 GetPosition() const { return m_position; }
    glm::vec3 GetFront() const { return m_front; }
    glm::vec3 GetUp() const { return m_up; }
    glm::vec3 GetRight() const { return m_right; }
    float GetYaw() const { return m_yaw; }
    float GetPitch() const { return m_pitch; }
    float GetFOV() const { return m_fov; }
    float GetNearPlane() const { return m_nearPlane; }
    float GetFarPlane() const { return m_farPlane; }

    // 设置相机参数
    void SetPosition(const glm::vec3& position);
    void SetYaw(float yaw);
    void SetPitch(float pitch);
    void SetFOV(float fov);
    void SetNearPlane(float nearPlane);
    void SetFarPlane(float farPlane);

    // 相机控制
    void ProcessKeyboard(int direction, float deltaTime); // 0=forward, 1=backward, 2=left, 3=right, 4=up, 5=down
    void ProcessMouseMovement(float xoffset, float yoffset, bool constrainPitch = true);
    void ProcessMouseScroll(float yoffset);

    // 相机模式
    void SetMode(CameraMode mode);
    CameraMode GetMode() const { return m_mode; }

    // Orbit模式特定
    void SetOrbitTarget(const glm::vec3& target);
    glm::vec3 GetOrbitTarget() const { return m_orbitTarget; }
    void SetOrbitDistance(float distance);
    float GetOrbitDistance() const { return m_orbitDistance; }
    void ProcessOrbitRotation(float deltaX, float deltaY);

    // 移动速度
    void SetMovementSpeed(float speed) { m_movementSpeed = speed; }
    float GetMovementSpeed() const { return m_movementSpeed; }
    void SetMouseSensitivity(float sensitivity) { m_mouseSensitivity = sensitivity; }
    float GetMouseSensitivity() const { return m_mouseSensitivity; }

private:
    void UpdateCameraVectors();

    // 相机属性
    glm::vec3 m_position;
    glm::vec3 m_front;
    glm::vec3 m_up;
    glm::vec3 m_right;
    glm::vec3 m_worldUp;

    // 欧拉角
    float m_yaw;
    float m_pitch;

    // 相机选项
    float m_movementSpeed;
    float m_mouseSensitivity;
    float m_fov;
    float m_nearPlane;
    float m_farPlane;

    // 相机模式
    CameraMode m_mode;

    // Orbit模式参数
    glm::vec3 m_orbitTarget;
    float m_orbitDistance;
};






