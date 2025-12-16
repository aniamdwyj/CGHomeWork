#pragma once

#include "GaussianCloud.h"
#include <string>
#include <functional>
#include <vector>
#include <fstream>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

class PLYLoader {
public:
    using ProgressCallback = std::function<void(float progress)>;

    PLYLoader();
    ~PLYLoader();

    // 加载PLY文件
    bool LoadFromFile(const std::string& filepath, GaussianCloud& cloud, ProgressCallback progressCallback = nullptr);

    // 获取最后错误信息
    std::string GetLastError() const { return m_lastError; }

private:
    struct PLYHeader {
        bool isBinary;
        int vertexCount;
        std::vector<std::string> properties;
        int propertyCount;
    };

    bool ParseHeader(std::ifstream& file, PLYHeader& header);
    bool LoadASCII(std::ifstream& file, const PLYHeader& header, GaussianCloud& cloud, ProgressCallback callback);
    bool LoadBinary(std::ifstream& file, const PLYHeader& header, GaussianCloud& cloud, ProgressCallback callback);
    
    glm::quat ParseRotation(const float* rot);
    glm::vec3 ParseColor(const float* f_dc);

    std::string m_lastError;
};

