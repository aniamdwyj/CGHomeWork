#include "PLYLoader.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <glm/gtc/quaternion.hpp>
#include <cmath>

PLYLoader::PLYLoader() {
}

PLYLoader::~PLYLoader() {
}

bool PLYLoader::ParseHeader(std::ifstream& file, PLYHeader& header) {
    std::string line;
    
    // 读取PLY标识
    std::getline(file, line);
    if (line != "ply") {
        m_lastError = "Not a valid PLY file";
        return false;
    }

    // 读取格式
    // PLY格式行格式: format <encoding> <version>
    // 例如: format ascii 1.0 或 format binary_little_endian 1.0
    std::getline(file, line);
    std::istringstream iss(line);
    std::string format, encoding, version;
    iss >> format;
    
    if (format != "format") {
        m_lastError = "Invalid PLY format line: " + line;
        return false;
    }
    
    // 读取编码方式（ascii, binary_little_endian, binary_big_endian）
    iss >> encoding;
    
    // 读取版本号（通常是1.0）
    iss >> version;
    
    // 支持ASCII和二进制格式
    if (encoding == "ascii") {
        header.isBinary = false;
    } else if (encoding == "binary_little_endian" || encoding == "binary_big_endian") {
        header.isBinary = true;
    } else {
        m_lastError = "Unsupported PLY encoding: " + encoding + " (line: " + line + ")";
        return false;
    }

    header.vertexCount = 0;
    header.properties.clear();

    // 解析头部
    while (std::getline(file, line)) {
        if (line == "end_header") {
            break;
        }

        std::istringstream iss(line);
        std::string keyword;
        iss >> keyword;

        if (keyword == "element") {
            std::string elementType;
            int count;
            iss >> elementType >> count;
            if (elementType == "vertex") {
                header.vertexCount = count;
            }
        } else if (keyword == "property") {
            std::string type, name;
            iss >> type >> name;
            header.properties.push_back(name);
        }
    }

    header.propertyCount = static_cast<int>(header.properties.size());
    return true;
}

glm::quat PLYLoader::ParseRotation(const float* rot) {
    // rot通常是4个float值，表示四元数 (w, x, y, z) 或 (x, y, z, w)
    // 3DGS通常使用 (w, x, y, z) 格式
    return glm::quat(rot[0], rot[1], rot[2], rot[3]);
}

glm::vec3 PLYLoader::ParseColor(const float* f_dc) {
    // f_dc是球谐函数的DC项，需要转换为RGB
    // 通常使用sigmoid函数: color = sigmoid(f_dc)
    auto sigmoid = [](float x) { return 1.0f / (1.0f + expf(-x)); };
    return glm::vec3(
        sigmoid(f_dc[0]),
        sigmoid(f_dc[1]),
        sigmoid(f_dc[2])
    );
}

bool PLYLoader::LoadASCII(std::ifstream& file, const PLYHeader& header, GaussianCloud& cloud, ProgressCallback callback) {
    cloud.Reserve(header.vertexCount);

    int propertyIndex = 0;
    std::vector<int> propertyIndices;
    
    // 查找需要的属性索引
    std::vector<std::string> requiredProps = {"x", "y", "z"};
    std::vector<std::string> optionalProps = {"nx", "ny", "nz", "f_dc_0", "f_dc_1", "f_dc_2", 
                                              "opacity", "scale_0", "scale_1", "scale_2",
                                              "rot_0", "rot_1", "rot_2", "rot_3"};
    
    for (const auto& prop : requiredProps) {
        auto it = std::find(header.properties.begin(), header.properties.end(), prop);
        if (it == header.properties.end()) {
            m_lastError = "Missing required property: " + prop;
            return false;
        }
        propertyIndices.push_back(static_cast<int>(std::distance(header.properties.begin(), it)));
    }

    // 查找可选属性
    int nxIdx = -1, nyIdx = -1, nzIdx = -1;
    int f_dc0Idx = -1, f_dc1Idx = -1, f_dc2Idx = -1;
    int opacityIdx = -1;
    int scale0Idx = -1, scale1Idx = -1, scale2Idx = -1;
    int rot0Idx = -1, rot1Idx = -1, rot2Idx = -1, rot3Idx = -1;

    for (size_t i = 0; i < header.properties.size(); ++i) {
        const std::string& prop = header.properties[i];
        if (prop == "nx") nxIdx = static_cast<int>(i);
        else if (prop == "ny") nyIdx = static_cast<int>(i);
        else if (prop == "nz") nzIdx = static_cast<int>(i);
        else if (prop == "f_dc_0") f_dc0Idx = static_cast<int>(i);
        else if (prop == "f_dc_1") f_dc1Idx = static_cast<int>(i);
        else if (prop == "f_dc_2") f_dc2Idx = static_cast<int>(i);
        else if (prop == "opacity") opacityIdx = static_cast<int>(i);
        else if (prop == "scale_0") scale0Idx = static_cast<int>(i);
        else if (prop == "scale_1") scale1Idx = static_cast<int>(i);
        else if (prop == "scale_2") scale2Idx = static_cast<int>(i);
        else if (prop == "rot_0") rot0Idx = static_cast<int>(i);
        else if (prop == "rot_1") rot1Idx = static_cast<int>(i);
        else if (prop == "rot_2") rot2Idx = static_cast<int>(i);
        else if (prop == "rot_3") rot3Idx = static_cast<int>(i);
    }

    // 读取顶点数据
    std::string line;
    int processed = 0;
    
    for (int i = 0; i < header.vertexCount; ++i) {
        std::getline(file, line);
        std::istringstream iss(line);
        
        std::vector<float> values(header.propertyCount);
        for (int j = 0; j < header.propertyCount; ++j) {
            iss >> values[j];
        }

        // 提取位置（注意：某些PLY文件Y轴可能是反的）
        glm::vec3 position(values[propertyIndices[0]], 
                          values[propertyIndices[1]], 
                          values[propertyIndices[2]]);
        // 如果需要，可以在这里翻转Y轴：position.y = -position.y;

        // 提取旋转（优先使用rot，否则使用法线）
        glm::quat rotation(1.0f, 0.0f, 0.0f, 0.0f);
        if (rot0Idx >= 0 && rot1Idx >= 0 && rot2Idx >= 0 && rot3Idx >= 0) {
            float rot[4] = {values[rot0Idx], values[rot1Idx], values[rot2Idx], values[rot3Idx]};
            rotation = ParseRotation(rot);
        } else if (nxIdx >= 0 && nyIdx >= 0 && nzIdx >= 0) {
            // 从法线构造旋转（简化处理）
            glm::vec3 normal(values[nxIdx], values[nyIdx], values[nzIdx]);
            // 这里可以构造一个基础的旋转，实际应用中可能需要更复杂的处理
            rotation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
        }

        // 提取缩放
        glm::vec3 scale(1.0f);
        if (scale0Idx >= 0 && scale1Idx >= 0 && scale2Idx >= 0) {
            // 注意：保持原始的log-space scale值，让着色器来应用exp
            scale = glm::vec3(values[scale0Idx], values[scale1Idx], values[scale2Idx]);
        }

        // 提取颜色
        glm::vec3 color(1.0f);
        if (f_dc0Idx >= 0 && f_dc1Idx >= 0 && f_dc2Idx >= 0) {
            float f_dc[3] = {values[f_dc0Idx], values[f_dc1Idx], values[f_dc2Idx]};
            color = ParseColor(f_dc);
        }

        // 提取不透明度
        float opacity = 1.0f;
        if (opacityIdx >= 0) {
            opacity = values[opacityIdx];
            // 应用sigmoid
            opacity = 1.0f / (1.0f + expf(-opacity));
        }

        cloud.AddGaussian(Gaussian(position, rotation, scale, color, opacity));

        processed++;
        if (callback && (processed % 1000 == 0 || processed == header.vertexCount)) {
            callback(static_cast<float>(processed) / header.vertexCount);
        }
    }

    return true;
}

bool PLYLoader::LoadBinary(std::ifstream& file, const PLYHeader& header, GaussianCloud& cloud, ProgressCallback callback) {
    cloud.Reserve(header.vertexCount);

    // 查找属性索引（与ASCII版本相同）
    int xIdx = -1, yIdx = -1, zIdx = -1;
    int nxIdx = -1, nyIdx = -1, nzIdx = -1;
    int f_dc0Idx = -1, f_dc1Idx = -1, f_dc2Idx = -1;
    int opacityIdx = -1;
    int scale0Idx = -1, scale1Idx = -1, scale2Idx = -1;
    int rot0Idx = -1, rot1Idx = -1, rot2Idx = -1, rot3Idx = -1;

    for (size_t i = 0; i < header.properties.size(); ++i) {
        const std::string& prop = header.properties[i];
        if (prop == "x") xIdx = static_cast<int>(i);
        else if (prop == "y") yIdx = static_cast<int>(i);
        else if (prop == "z") zIdx = static_cast<int>(i);
        else if (prop == "nx") nxIdx = static_cast<int>(i);
        else if (prop == "ny") nyIdx = static_cast<int>(i);
        else if (prop == "nz") nzIdx = static_cast<int>(i);
        else if (prop == "f_dc_0") f_dc0Idx = static_cast<int>(i);
        else if (prop == "f_dc_1") f_dc1Idx = static_cast<int>(i);
        else if (prop == "f_dc_2") f_dc2Idx = static_cast<int>(i);
        else if (prop == "opacity") opacityIdx = static_cast<int>(i);
        else if (prop == "scale_0") scale0Idx = static_cast<int>(i);
        else if (prop == "scale_1") scale1Idx = static_cast<int>(i);
        else if (prop == "scale_2") scale2Idx = static_cast<int>(i);
        else if (prop == "rot_0") rot0Idx = static_cast<int>(i);
        else if (prop == "rot_1") rot1Idx = static_cast<int>(i);
        else if (prop == "rot_2") rot2Idx = static_cast<int>(i);
        else if (prop == "rot_3") rot3Idx = static_cast<int>(i);
    }

    if (xIdx < 0 || yIdx < 0 || zIdx < 0) {
        m_lastError = "Missing required position properties";
        return false;
    }

    // 读取二进制数据
    // 假设所有属性都是float类型（简化处理）
    int floatCount = header.propertyCount;
    std::vector<float> buffer(floatCount);
    
    int processed = 0;
    for (int i = 0; i < header.vertexCount; ++i) {
        file.read(reinterpret_cast<char*>(buffer.data()), floatCount * sizeof(float));
        
        if (file.fail()) {
            m_lastError = "Failed to read binary data";
            return false;
        }

        // 提取数据（与ASCII版本相同的逻辑）
        glm::vec3 position(buffer[xIdx], buffer[yIdx], buffer[zIdx]);
        // 如果需要，可以在这里翻转Y轴：position.y = -position.y;

        glm::quat rotation(1.0f, 0.0f, 0.0f, 0.0f);
        if (rot0Idx >= 0 && rot1Idx >= 0 && rot2Idx >= 0 && rot3Idx >= 0) {
            float rot[4] = {buffer[rot0Idx], buffer[rot1Idx], buffer[rot2Idx], buffer[rot3Idx]};
            rotation = ParseRotation(rot);
        }

        glm::vec3 scale(1.0f);
        if (scale0Idx >= 0 && scale1Idx >= 0 && scale2Idx >= 0) {
            // 注意：保持原始的log-space scale值，让着色器来应用exp
            scale = glm::vec3(buffer[scale0Idx], buffer[scale1Idx], buffer[scale2Idx]);
        }

        glm::vec3 color(1.0f);
        if (f_dc0Idx >= 0 && f_dc1Idx >= 0 && f_dc2Idx >= 0) {
            float f_dc[3] = {buffer[f_dc0Idx], buffer[f_dc1Idx], buffer[f_dc2Idx]};
            color = ParseColor(f_dc);
        }

        float opacity = 1.0f;
        if (opacityIdx >= 0) {
            opacity = 1.0f / (1.0f + expf(-buffer[opacityIdx]));
        }

        cloud.AddGaussian(Gaussian(position, rotation, scale, color, opacity));

        processed++;
        if (callback && (processed % 1000 == 0 || processed == header.vertexCount)) {
            callback(static_cast<float>(processed) / header.vertexCount);
        }
    }

    return true;
}

bool PLYLoader::LoadFromFile(const std::string& filepath, GaussianCloud& cloud, ProgressCallback progressCallback) {
    std::ifstream file(filepath, std::ios::binary);
    if (!file.is_open()) {
        m_lastError = "Failed to open file: " + filepath;
        return false;
    }

    PLYHeader header;
    if (!ParseHeader(file, header)) {
        std::cerr << "PLYLoader Error: " << m_lastError << std::endl;
        file.close();
        return false;
    }

    if (header.vertexCount == 0) {
        m_lastError = "No vertices found in PLY file";
        std::cerr << "PLYLoader Error: " << m_lastError << std::endl;
        file.close();
        return false;
    }

    cloud.Clear();

    bool success = false;
    if (header.isBinary) {
        success = LoadBinary(file, header, cloud, progressCallback);
    } else {
        success = LoadASCII(file, header, cloud, progressCallback);
    }

    file.close();
    return success;
}

