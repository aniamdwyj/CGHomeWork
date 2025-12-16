#include "Light.h"

Light::Light(LightType type)
    : m_type(type)
    , m_color(1.0f, 1.0f, 1.0f)
    , m_intensity(1.0f)
{
}

DirectionalLight::DirectionalLight()
    : Light(LightType::Directional)
    , m_direction(0.0f, -1.0f, 0.0f)
{
}

PointLight::PointLight()
    : Light(LightType::Point)
    , m_position(0.0f)
    , m_range(10.0f)
{
}

SpotLight::SpotLight()
    : Light(LightType::Spot)
    , m_position(0.0f)
    , m_direction(0.0f, -1.0f, 0.0f)
    , m_cutoff(glm::cos(glm::radians(12.5f)))
    , m_outerCutoff(glm::cos(glm::radians(17.5f)))
{
}






