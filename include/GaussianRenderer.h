#pragma once

#include "GaussianCloud.h"
#include "Shader.h"
#include "Camera.h"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <chrono>

class GaussianRenderer {
public:
    GaussianRenderer();
    ~GaussianRenderer();

    bool Initialize();
    void Render(const GaussianCloud& cloud, const Camera& camera, int screenWidth, int screenHeight);
    void SetOpacityScale(float scale) { m_opacityScale = scale; }
    void SetColorScale(float scale) { m_colorScale = scale; }

    // 性能统计
    float GetLastSortTime() const { return m_lastSortTime; }
    float GetLastRenderTime() const { return m_lastRenderTime; }

private:
    void SetupBuffers();
    void UpdateBuffers(const GaussianCloud& cloud);
    void SortGaussians(const GaussianCloud& cloud, const glm::mat4& viewMatrix);

    Shader m_shader;
    GLuint m_VAO;
    GLuint m_VBO;
    
    // 渲染状态
    float m_opacityScale;
    float m_colorScale;
    
    // 性能计时
    float m_lastSortTime;
    float m_lastRenderTime;
    
    // 临时存储排序后的索引
    std::vector<size_t> m_sortedIndices;
    std::vector<Gaussian> m_sortedGaussians;
    
    // 实际渲染的点数（可能被限制）
    size_t m_actualRenderCount;
};






