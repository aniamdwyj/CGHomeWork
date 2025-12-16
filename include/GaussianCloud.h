#pragma once

#include "Gaussian.h"
#include <vector>
#include <glm/glm.hpp>

struct BoundingBox {
    glm::vec3 min;
    glm::vec3 max;
    
    BoundingBox() : min(0.0f), max(0.0f) {}
    BoundingBox(const glm::vec3& min, const glm::vec3& max) : min(min), max(max) {}
    
    glm::vec3 GetCenter() const { return (min + max) * 0.5f; }
    glm::vec3 GetSize() const { return max - min; }
};

class GaussianCloud {
public:
    GaussianCloud();
    ~GaussianCloud();

    // 添加高斯点
    void AddGaussian(const Gaussian& gaussian);
    void AddGaussians(const std::vector<Gaussian>& gaussians);
    void Reserve(size_t count);

    // 访问
    const Gaussian& GetGaussian(size_t index) const;
    Gaussian& GetGaussian(size_t index);
    size_t GetCount() const { return m_gaussians.size(); }
    bool IsEmpty() const { return m_gaussians.empty(); }

    // 迭代器
    std::vector<Gaussian>::iterator begin() { return m_gaussians.begin(); }
    std::vector<Gaussian>::iterator end() { return m_gaussians.end(); }
    std::vector<Gaussian>::const_iterator begin() const { return m_gaussians.begin(); }
    std::vector<Gaussian>::const_iterator end() const { return m_gaussians.end(); }

    // 统计信息
    BoundingBox GetBoundingBox() const;
    glm::vec3 GetCenter() const;
    float GetAverageOpacity() const;

    // 清空
    void Clear();

    // 排序（用于渲染）
    void SortByDepth(const glm::mat4& viewMatrix);

private:
    std::vector<Gaussian> m_gaussians;
};






