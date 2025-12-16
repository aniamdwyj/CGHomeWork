#pragma once

#include <glm/glm.hpp>
#include <string>

struct Material {
    std::string name;
    glm::vec3 albedo;        // 基础颜色
    float metallic;          // 金属度
    float roughness;         // 粗糙度
    glm::vec3 emissive;      // 自发光
    float opacity;           // 不透明度
    
    std::string albedoTexture;
    std::string normalTexture;
    std::string metallicRoughnessTexture;
    std::string emissiveTexture;

    Material()
        : name("Default")
        , albedo(0.8f, 0.8f, 0.8f)
        , metallic(0.0f)
        , roughness(0.5f)
        , emissive(0.0f)
        , opacity(1.0f)
    {
    }
};






