#include "Gaussian.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <cmath>

Gaussian::Gaussian()
    : m_position(0.0f)
    , m_rotation(1.0f, 0.0f, 0.0f, 0.0f)
    , m_scale(1.0f)
    , m_color(1.0f)
    , m_opacity(1.0f)
{
}

Gaussian::Gaussian(const glm::vec3& position, const glm::quat& rotation, const glm::vec3& scale, const glm::vec3& color, float opacity)
    : m_position(position)
    , m_rotation(rotation)
    , m_scale(scale)
    , m_color(color)
    , m_opacity(opacity)
{
}

glm::mat3 Gaussian::GetCovariance3D() const {
    // 从旋转四元数和缩放向量计算3D协方差矩阵
    // 协方差矩阵 = R * S * S^T * R^T
    // 其中R是旋转矩阵，S是对角缩放矩阵
    
    glm::mat3 R = glm::mat3_cast(m_rotation);
    glm::mat3 S = glm::mat3(
        m_scale.x, 0.0f, 0.0f,
        0.0f, m_scale.y, 0.0f,
        0.0f, 0.0f, m_scale.z
    );
    
    // S * S^T = S^2 (因为S是对角矩阵)
    glm::mat3 S2 = S * S;
    
    // R * S^2 * R^T
    return R * S2 * glm::transpose(R);
}

glm::mat2 Gaussian::GetCovariance2D(const glm::mat4& viewMatrix, const glm::mat4& projMatrix, float focalX, float focalY) const {
    // 将3D协方差投影到2D屏幕空间
    glm::mat3 cov3D = GetCovariance3D();
    
    // 计算视图空间位置
    glm::vec4 pos4 = viewMatrix * glm::vec4(m_position, 1.0f);
    glm::vec3 posView = glm::vec3(pos4) / pos4.w;
    
    // 计算雅可比矩阵 J = d(proj(pos))/d(pos)
    // 对于透视投影: proj = [fx * x/z, fy * y/z]
    float z = posView.z;
    if (z <= 0.0f) {
        // 点在相机后面，返回一个大的协方差
        return glm::mat2(1000.0f);
    }
    
    float fx = focalX;
    float fy = focalY;
    
    // 雅可比矩阵
    glm::mat3 J = glm::mat3(
        fx / z, 0.0f, -fx * posView.x / (z * z),
        0.0f, fy / z, -fy * posView.y / (z * z),
        0.0f, 0.0f, 0.0f
    );
    
    // 2D协方差 = J * cov3D * J^T
    glm::mat3 cov2D_full = J * cov3D * glm::transpose(J);
    
    // 提取2x2矩阵（只取前两行两列）
    glm::mat2 cov2D = glm::mat2(
        cov2D_full[0][0], cov2D_full[0][1],
        cov2D_full[1][0], cov2D_full[1][1]
    );
    
    // 添加小的正则化项以确保数值稳定性
    cov2D[0][0] += 0.3f;
    cov2D[1][1] += 0.3f;
    
    return cov2D;
}

float Gaussian::GetDepth(const glm::mat4& viewMatrix) const {
    glm::vec4 pos4 = viewMatrix * glm::vec4(m_position, 1.0f);
    return pos4.z / pos4.w; // 视图空间Z坐标
}

glm::vec2 Gaussian::ProjectToScreen(const glm::mat4& mvpMatrix, int screenWidth, int screenHeight) const {
    glm::vec4 clipPos = mvpMatrix * glm::vec4(m_position, 1.0f);
    
    // 透视除法
    glm::vec3 ndc = glm::vec3(clipPos) / clipPos.w;
    
    // 转换到屏幕坐标
    float x = (ndc.x + 1.0f) * 0.5f * screenWidth;
    float y = (1.0f - ndc.y) * 0.5f * screenHeight; // 翻转Y轴
    
    return glm::vec2(x, y);
}

