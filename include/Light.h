#pragma once

#include <glm/glm.hpp>

enum class LightType {
    Directional,
    Point,
    Spot
};

class Light {
public:
    Light(LightType type);
    virtual ~Light() = default;

    LightType GetType() const { return m_type; }
    
    glm::vec3 GetColor() const { return m_color; }
    float GetIntensity() const { return m_intensity; }
    
    void SetColor(const glm::vec3& color) { m_color = color; }
    void SetIntensity(float intensity) { m_intensity = intensity; }

protected:
    LightType m_type;
    glm::vec3 m_color;
    float m_intensity;
};

class DirectionalLight : public Light {
public:
    DirectionalLight();
    glm::vec3 GetDirection() const { return m_direction; }
    void SetDirection(const glm::vec3& direction) { m_direction = glm::normalize(direction); }

private:
    glm::vec3 m_direction;
};

class PointLight : public Light {
public:
    PointLight();
    glm::vec3 GetPosition() const { return m_position; }
    float GetRange() const { return m_range; }
    
    void SetPosition(const glm::vec3& position) { m_position = position; }
    void SetRange(float range) { m_range = range; }

private:
    glm::vec3 m_position;
    float m_range;
};

class SpotLight : public Light {
public:
    SpotLight();
    glm::vec3 GetPosition() const { return m_position; }
    glm::vec3 GetDirection() const { return m_direction; }
    float GetCutoff() const { return m_cutoff; }
    float GetOuterCutoff() const { return m_outerCutoff; }
    
    void SetPosition(const glm::vec3& position) { m_position = position; }
    void SetDirection(const glm::vec3& direction) { m_direction = glm::normalize(direction); }
    void SetCutoff(float cutoff) { m_cutoff = cutoff; }
    void SetOuterCutoff(float outerCutoff) { m_outerCutoff = outerCutoff; }

private:
    glm::vec3 m_position;
    glm::vec3 m_direction;
    float m_cutoff;
    float m_outerCutoff;
};






