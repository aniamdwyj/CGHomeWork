#include "GaussianRenderer.h"
#include "Application.h"
#include <algorithm>
#include <chrono>
#include <iostream>
#include <cfloat>

struct GaussianDepth {
    size_t index;
    float depth;
    
    bool operator<(const GaussianDepth& other) const {
        return depth > other.depth; // 从后往前排序
    }
};

GaussianRenderer::GaussianRenderer()
    : m_VAO(0)
    , m_VBO(0)
    , m_opacityScale(1.0f)
    , m_colorScale(1.0f)
    , m_lastSortTime(0.0f)
    , m_lastRenderTime(0.0f)
    , m_actualRenderCount(0)
{
}

GaussianRenderer::~GaussianRenderer() {
    if (m_VAO != 0) {
        glDeleteVertexArrays(1, &m_VAO);
    }
    if (m_VBO != 0) {
        glDeleteBuffers(1, &m_VBO);
    }
}

bool GaussianRenderer::Initialize() {
    std::cout << "=== GaussianRenderer::Initialize() 开始 ===" << std::endl;
    
    // DEBUG: 暂时使用简单点着色器（不带 Geometry Shader）来排查问题
    // 恢复为 gaussian.vert 和 gaussian.frag (不使用 Geometry Shader, 使用 Vertex Instancing)
    std::string vertPath = Application::GetResourcePath("shaders/gaussian.vert");
    std::string fragPath = Application::GetResourcePath("shaders/gaussian.frag");
    
    std::cout << "  顶点着色器: " << vertPath << std::endl;
    std::cout << "  片段着色器: " << fragPath << std::endl;
    
    // 注意：只传两个参数，不加载 Geometry Shader
    if (!m_shader.LoadFromFiles(vertPath, fragPath)) {
        std::cerr << "!!! 着色器加载失败 !!!" << std::endl;
        return false;
    }
    
    std::cout << "  ✓ 着色器加载成功（Instanced Rendering 模式）" << std::endl;

    std::cout << "  开始设置缓冲区..." << std::endl;
    SetupBuffers();
    
    std::cout << "  VAO = " << m_VAO << ", VBO = " << m_VBO << std::endl;
    
    if (m_VAO == 0 || m_VBO == 0) {
        std::cerr << "!!! 警告: VAO 或 VBO 为 0 !!!" << std::endl;
        return false;
    }
    
    std::cout << "=== GaussianRenderer::Initialize() 完成 ===" << std::endl;
    return true;
}

void GaussianRenderer::SetupBuffers() {
    std::cout << "    SetupBuffers: 生成 VAO 和 VBO..." << std::endl;
    
    glGenVertexArrays(1, &m_VAO);
    GLenum error = glGetError();
    if (error != GL_NO_ERROR) {
        std::cerr << "    !!! glGenVertexArrays 错误: " << error << std::endl;
    }
    
    glGenBuffers(1, &m_VBO);
    error = glGetError();
    if (error != GL_NO_ERROR) {
        std::cerr << "    !!! glGenBuffers 错误: " << error << std::endl;
    }
    
    std::cout << "    生成的 VAO=" << m_VAO << ", VBO=" << m_VBO << std::endl;
    
    glBindVertexArray(m_VAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    
    // 顶点属性布局
    // position (vec3)
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 14, (void*)0);
    glVertexAttribDivisor(0, 1); // 每个Instance更新一次
    
    // rotation (vec4 quaternion)
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(float) * 14, (void*)(sizeof(float) * 3));
    glVertexAttribDivisor(1, 1);
    
    // scale (vec3)
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 14, (void*)(sizeof(float) * 7));
    glVertexAttribDivisor(2, 1);
    
    // color (vec3)
    glEnableVertexAttribArray(3);
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 14, (void*)(sizeof(float) * 10));
    glVertexAttribDivisor(3, 1);
    
    // opacity (float)
    glEnableVertexAttribArray(4);
    glVertexAttribPointer(4, 1, GL_FLOAT, GL_FALSE, sizeof(float) * 14, (void*)(sizeof(float) * 13));
    glVertexAttribDivisor(4, 1);
    
    error = glGetError();
    if (error != GL_NO_ERROR) {
        std::cerr << "    !!! 设置顶点属性时出错: " << error << std::endl;
    }
    
    glBindVertexArray(0);
    
    std::cout << "    SetupBuffers: 完成" << std::endl;
}

void GaussianRenderer::UpdateBuffers(const GaussianCloud& cloud) {
    if (cloud.IsEmpty()) {
        return;
    }

    size_t count = cloud.GetCount();
    
    // 平衡质量和性能：30万点在修复bug后性能可接受
    const size_t MAX_POINTS = 500000;  // 30万个点（平衡质量和流畅度）
    size_t actualCount = std::min(count, MAX_POINTS);

    // 准备顶点数据
    std::vector<float> vertexData;
    vertexData.reserve(actualCount * 14); // 每个高斯点14个float
    
    // 计算实际渲染的点的边界框（调试用）
    static bool printedBBox = false;
    glm::vec3 minPos(FLT_MAX), maxPos(-FLT_MAX);
    
    for (size_t i = 0; i < actualCount; ++i) {
        const Gaussian& g = cloud.GetGaussian(i);
        
        glm::vec3 pos = g.GetPosition();
        glm::quat rot = g.GetRotation();
        glm::vec3 scale = g.GetScale();
        glm::vec3 color = g.GetColor() * m_colorScale;
        float opacity = g.GetOpacity() * m_opacityScale;
        
        // 更新边界框
        if (!printedBBox) {
            minPos = glm::min(minPos, pos);
            maxPos = glm::max(maxPos, pos);
        }

        // 位置
        vertexData.push_back(pos.x);
        vertexData.push_back(pos.y);
        vertexData.push_back(pos.z);
        
        // 旋转（四元数 w, x, y, z）
        vertexData.push_back(rot.w);
        vertexData.push_back(rot.x);
        vertexData.push_back(rot.y);
        vertexData.push_back(rot.z);
        
        // 缩放
        vertexData.push_back(scale.x);
        vertexData.push_back(scale.y);
        vertexData.push_back(scale.z);
        
        // 颜色
        vertexData.push_back(color.r);
        vertexData.push_back(color.g);
        vertexData.push_back(color.b);
        
        // 不透明度
        vertexData.push_back(opacity);
    }
    
    // 打印实际渲染的点的边界框
    if (!printedBBox) {
        glm::vec3 center = (minPos + maxPos) * 0.5f;
        glm::vec3 size = maxPos - minPos;
        std::cout << "\n!!! 实际渲染的点的边界框 !!!" << std::endl;
        std::cout << "  渲染点数: " << actualCount << " / " << count << std::endl;
        std::cout << "  边界框中心: (" << center.x << ", " << center.y << ", " << center.z << ")" << std::endl;
        std::cout << "  边界框大小: (" << size.x << ", " << size.y << ", " << size.z << ")" << std::endl;
        std::cout << "  最大尺寸: " << glm::max(glm::max(size.x, size.y), size.z) << std::endl;
        printedBBox = true;
    }
    
    // 更新VBO
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferData(GL_ARRAY_BUFFER, vertexData.size() * sizeof(float), vertexData.data(), GL_DYNAMIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    
    // 保存实际渲染的点数
    m_actualRenderCount = actualCount;
}

void GaussianRenderer::SortGaussians(const GaussianCloud& cloud, const glm::mat4& viewMatrix) {
    auto startTime = std::chrono::high_resolution_clock::now();

    if (cloud.IsEmpty()) {
        m_lastSortTime = 0.0f;
        return;
    }

    // 限制排序的点数（与UpdateBuffers保持一致）
    const size_t MAX_POINTS = 500000;
    size_t count = std::min(cloud.GetCount(), MAX_POINTS);

    // 计算每个高斯点的深度
    std::vector<GaussianDepth> depths;
    depths.reserve(count);
    
    for (size_t i = 0; i < count; ++i) {
        float depth = cloud.GetGaussian(i).GetDepth(viewMatrix);
        depths.push_back({i, depth});
    }
    
    // 排序
    std::sort(depths.begin(), depths.end());

    // 保存排序后的索引
    m_sortedIndices.clear();
    m_sortedIndices.reserve(depths.size());
    for (const auto& d : depths) {
        m_sortedIndices.push_back(d.index);
    }

    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime);
    m_lastSortTime = duration.count() / 1000.0f; // 转换为毫秒
}

void GaussianRenderer::Render(const GaussianCloud& cloud, const Camera& camera, int screenWidth, int screenHeight) {
    if (cloud.IsEmpty()) {
        return;
    }

    auto startTime = std::chrono::high_resolution_clock::now();
    
    // 打印接收到的参数
    static int paramDebug = 0;
    if (paramDebug < 2) {
        std::cout << "!!! GaussianRenderer::Render 接收到的参数 !!!" << std::endl;
        std::cout << "  screenWidth = " << screenWidth << std::endl;
        std::cout << "  screenHeight = " << screenHeight << std::endl;
        paramDebug++;
    }

    // 获取视图矩阵
    glm::mat4 viewMatrix = camera.GetViewMatrix();
    
    // 首次渲染时必须立即更新缓冲区
    static bool bufferInitialized = false;
    static int renderCount = 0;
    
    if (!bufferInitialized) {
        std::cout << "=== 首次渲染：初始化缓冲区 ===" << std::endl;
        // 首次不排序，直接使用原始顺序（节省时间）
        UpdateBuffers(cloud);
        std::cout << "=== 缓冲区初始化完成，准备渲染 " << m_actualRenderCount << " 个点 ===" << std::endl;
        bufferInitialized = true;
    } else {
        // 每25帧重新排序一次（提升混合质量）
        static int frameSkip = 0;
        frameSkip++;
        
        if (frameSkip % 25 == 0) {
            // 排序和更新缓冲区（3DGS需要从后往前绘制）
            SortGaussians(cloud, viewMatrix);
            UpdateBuffers(cloud);
        }
    }
    
    // 如果缓冲区还没初始化，不要绘制
    if (m_actualRenderCount == 0) {
        std::cout << "警告: m_actualRenderCount = 0, 跳过渲染" << std::endl;
        return;
    }

    // 设置渲染状态（3DGS标准设置）
    glDisable(GL_DEPTH_TEST);  // 禁用深度测试（使用排序代替）
    glDepthMask(GL_FALSE);      // 不写入深度缓冲
    glEnable(GL_BLEND);
    // 预乘Alpha混合（前景 over 背景）
    glBlendFuncSeparate(GL_ONE, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    glBlendEquation(GL_FUNC_ADD);
    
    // 启用程序控制点大小（重要！）
    glEnable(GL_PROGRAM_POINT_SIZE);
    
    // 使用着色器
    m_shader.Use();
    
    // 设置uniform（Gaussian Splatting 需要 view, projection, viewportSize, focalLength）
    float aspectRatio = static_cast<float>(screenWidth) / static_cast<float>(screenHeight);
    glm::mat4 projMatrix = camera.GetProjectionMatrix(aspectRatio);
    
    m_shader.SetMat4("view", viewMatrix);
    m_shader.SetMat4("projection", projMatrix);
    m_shader.SetVec2("viewportSize", glm::vec2(screenWidth, screenHeight));
    
    // 计算焦距（基于相机的FOV）
    float fov = camera.GetFOV();
    float focalLength = static_cast<float>(screenHeight) / (2.0f * tanf(glm::radians(fov) * 0.5f));
    m_shader.SetFloat("focalLength", focalLength);
    
    // 渲染
    glBindVertexArray(m_VAO);
    
    // 使用 Instancing 绘制
    // 每个 Instance 是一个 Gaussian 点，我们为每个点绘制一个 Quad (4个顶点)
    // Vertex Shader 会根据 gl_VertexID 生成 Quad 的顶点
    glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, static_cast<GLsizei>(m_actualRenderCount));
    
    if (renderCount < 3) {
        glm::vec3 camPos = camera.GetPosition();
        
        // 检查实际的视口设置
        GLint viewport[4];
        glGetIntegerv(GL_VIEWPORT, viewport);
        
        // 检查裁剪测试状态
        GLboolean scissorEnabled = glIsEnabled(GL_SCISSOR_TEST);
        GLint scissorBox[4];
        glGetIntegerv(GL_SCISSOR_BOX, scissorBox);
        
        std::cout << ">>> 渲染帧 " << renderCount << ": 绘制 " << m_actualRenderCount << " 个点" << std::endl;
        std::cout << "    视口: [" << viewport[0] << ", " << viewport[1] << ", " 
                  << viewport[2] << ", " << viewport[3] << "]" << std::endl;
        std::cout << "    裁剪测试: " << (scissorEnabled ? "启用" : "禁用") << std::endl;
        if (scissorEnabled) {
            std::cout << "    裁剪区域: [" << scissorBox[0] << ", " << scissorBox[1] << ", " 
                      << scissorBox[2] << ", " << scissorBox[3] << "]" << std::endl;
        }
        std::cout << "    屏幕大小: " << screenWidth << "x" << screenHeight << std::endl;
        std::cout << "    aspectRatio: " << aspectRatio << std::endl;
        
        // 打印投影矩阵的第一行（用于检查缩放）
        std::cout << "    投影矩阵[0][0]: " << projMatrix[0][0] << " (控制水平缩放)" << std::endl;
        std::cout << "    投影矩阵[1][1]: " << projMatrix[1][1] << " (控制垂直缩放)" << std::endl;
        
        // 检查第一个点的变换
        if (m_actualRenderCount > 0) {
            const Gaussian& g = cloud.GetGaussian(0);
            glm::vec3 pos = g.GetPosition();
            glm::vec4 worldPos = glm::vec4(pos, 1.0f);
            glm::vec4 viewPos = viewMatrix * worldPos;
            glm::vec4 clipPos = projMatrix * viewPos;
            glm::vec3 ndcPos = glm::vec3(clipPos) / clipPos.w;
            
            std::cout << "    第一个点: 世界(" << pos.x << "," << pos.y << "," << pos.z << ")" << std::endl;
            std::cout << "              视图(" << viewPos.x << "," << viewPos.y << "," << viewPos.z << ")" << std::endl;
            std::cout << "              NDC(" << ndcPos.x << "," << ndcPos.y << "," << ndcPos.z << ")" << std::endl;
        }
    }
    
    if (renderCount < 3) {
        GLenum error = glGetError();
        if (error != GL_NO_ERROR) {
            std::cout << "!!! OpenGL 错误: " << error << std::endl;
        } else {
            std::cout << "<<< 渲染帧 " << renderCount << " 完成，无OpenGL错误" << std::endl;
        }
        renderCount++;
    }
    
    glBindVertexArray(0);

    // 恢复渲染状态
    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime);
    m_lastRenderTime = duration.count() / 1000.0f; // 转换为毫秒
}






