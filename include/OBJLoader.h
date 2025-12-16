#pragma once

#include "Mesh.h"
#include <string>
#include <vector>
#include <memory>

struct Material {
    std::string name;
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
    float shininess;
    std::string diffuseTexture;
    std::string normalTexture;
};

class OBJLoader {
public:
    OBJLoader();
    ~OBJLoader();

    // 加载OBJ文件
    bool LoadFromFile(const std::string& filepath, std::vector<std::shared_ptr<Mesh>>& meshes, std::vector<Material>& materials);

    // 获取最后错误信息
    std::string GetLastError() const { return m_lastError; }

private:
    std::string m_lastError;
};






