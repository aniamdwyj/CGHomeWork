#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

class Gaussian {
public:
    Gaussian();
    Gaussian(const glm::vec3& position, 
             const glm::quat& rotation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f),
             const glm::vec3& scale = glm::vec3(1.0f),
             const glm::vec3& color = glm::vec3(1.0f),
             float opacity = 1.0f);

    // 属性访问
    glm::vec3 GetPosition() const { return m_position; }
    glm::quat GetRotation() const { return m_rotation; }
    glm::vec3 GetScale() const { return m_scale; }
    glm::vec3 GetColor() const { return m_color; }
    float GetOpacity() const { return m_opacity; }

    void SetPosition(const glm::vec3& position) { m_position = position; }
    void SetRotation(const glm::quat& rotation) { m_rotation = rotation; }
    void SetScale(const glm::vec3& scale) { m_scale = scale; }
    void SetColor(const glm::vec3& color) { m_color = color; }
    void SetOpacity(float opacity) { m_opacity = opacity; }

    // 协方差矩阵计算
    glm::mat3 GetCovariance3D() const;
    glm::mat2 GetCovariance2D(const glm::mat4& viewMatrix, const glm::mat4& projMatrix, float focalX, float focalY) const;

    // 深度计算（用于排序）
    float GetDepth(const glm::mat4& viewMatrix) const;

    // 屏幕空间投影
    glm::vec2 ProjectToScreen(const glm::mat4& mvpMatrix, int screenWidth, int screenHeight) const;

private:
    glm::vec3 m_position;
    glm::quat m_rotation;
    glm::vec3 m_scale;
    glm::vec3 m_color;
    float m_opacity;
};






