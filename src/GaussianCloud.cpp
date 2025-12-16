#include "GaussianCloud.h"
#include <algorithm>
#include <limits>

GaussianCloud::GaussianCloud() {
}

GaussianCloud::~GaussianCloud() {
    Clear();
}

void GaussianCloud::AddGaussian(const Gaussian& gaussian) {
    m_gaussians.push_back(gaussian);
}

void GaussianCloud::AddGaussians(const std::vector<Gaussian>& gaussians) {
    m_gaussians.insert(m_gaussians.end(), gaussians.begin(), gaussians.end());
}

void GaussianCloud::Reserve(size_t count) {
    m_gaussians.reserve(count);
}

const Gaussian& GaussianCloud::GetGaussian(size_t index) const {
    return m_gaussians[index];
}

Gaussian& GaussianCloud::GetGaussian(size_t index) {
    return m_gaussians[index];
}

BoundingBox GaussianCloud::GetBoundingBox() const {
    if (m_gaussians.empty()) {
        return BoundingBox();
    }

    glm::vec3 minPos(std::numeric_limits<float>::max());
    glm::vec3 maxPos(std::numeric_limits<float>::lowest());

    for (const auto& g : m_gaussians) {
        glm::vec3 pos = g.GetPosition();
        minPos = glm::min(minPos, pos);
        maxPos = glm::max(maxPos, pos);
    }

    return BoundingBox(minPos, maxPos);
}

glm::vec3 GaussianCloud::GetCenter() const {
    if (m_gaussians.empty()) {
        return glm::vec3(0.0f);
    }

    glm::vec3 sum(0.0f);
    for (const auto& g : m_gaussians) {
        sum += g.GetPosition();
    }
    return sum / static_cast<float>(m_gaussians.size());
}

float GaussianCloud::GetAverageOpacity() const {
    if (m_gaussians.empty()) {
        return 0.0f;
    }

    float sum = 0.0f;
    for (const auto& g : m_gaussians) {
        sum += g.GetOpacity();
    }
    return sum / static_cast<float>(m_gaussians.size());
}

void GaussianCloud::Clear() {
    m_gaussians.clear();
}

void GaussianCloud::SortByDepth(const glm::mat4& viewMatrix) {
    std::sort(m_gaussians.begin(), m_gaussians.end(),
        [&viewMatrix](const Gaussian& a, const Gaussian& b) {
            return a.GetDepth(viewMatrix) > b.GetDepth(viewMatrix); // 从后往前排序
        });
}






