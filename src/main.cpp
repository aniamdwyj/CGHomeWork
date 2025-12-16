#include "Application.h"
#include "Camera.h"
#include "Shader.h"
#include "Mesh.h"
#include "GaussianRenderer.h"
#include "GaussianCloud.h"
#include "PLYLoader.h"
#include "FileDialog.h"
#include <imgui.h>
#include <iostream>
#include <algorithm>
#include <glad/glad.h>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/string_cast.hpp>

class MyApplication : public Application {
private:
    std::unique_ptr<Camera> m_camera;
    std::unique_ptr<Shader> m_shader;
    std::unique_ptr<Mesh> m_testCube;
    
    // 3DGS渲染相关
    std::unique_ptr<GaussianRenderer> m_gaussianRenderer;
    std::unique_ptr<GaussianCloud> m_gaussianCloud;
    std::unique_ptr<PLYLoader> m_plyLoader;
    bool m_hasGaussianData;
    float m_opacityScale;
    float m_colorScale;
    bool m_flipYAxis;  // Y轴翻转标志
    
    glm::mat4 m_modelMatrix;
    float m_rotationAngle;
    bool m_firstMouse;
    float m_lastMouseX;
    float m_lastMouseY;
    bool m_mousePressed;
    
    // 文件加载相关
    bool m_showLoadProgress;
    float m_loadProgress;
    std::string m_loadStatus;

public:
    MyApplication() 
        : Application(1280, 720, "3DGS 渲染器")
        , m_hasGaussianData(false)
        , m_opacityScale(1.0f)
        , m_colorScale(1.0f)
        , m_flipYAxis(false)
        , m_rotationAngle(0.0f)
        , m_firstMouse(true)
        , m_lastMouseX(640.0f)
        , m_lastMouseY(360.0f)
        , m_mousePressed(false)
        , m_showLoadProgress(false)
        , m_loadProgress(0.0f)
    {
        // 创建相机（位置在原点后方5个单位）
        // Up向量使用 (0, -1, 0) 来修正"倒立"问题
        m_camera = std::make_unique<Camera>(
            glm::vec3(0.0f, 0.0f, 5.0f),
            glm::vec3(0.0f, -1.0f, 0.0f),  // 反转Up向量！
            -90.0f,
            0.0f
        );
        m_camera->SetMovementSpeed(5.0f);
        m_camera->SetMouseSensitivity(0.1f);
        
        m_modelMatrix = glm::mat4(1.0f);
        
        // 初始化3DGS相关组件
        m_gaussianCloud = std::make_unique<GaussianCloud>();
        m_gaussianRenderer = std::make_unique<GaussianRenderer>();
        m_plyLoader = std::make_unique<PLYLoader>();
    }

    void OnInitialize() override {
        std::cout << "Application initialized!" << std::endl;
        
        // 加载着色器（使用资源路径查找）
        m_shader = std::make_unique<Shader>();
        std::string vertPath = Application::GetResourcePath("shaders/mesh.vert");
        std::string fragPath = Application::GetResourcePath("shaders/mesh.frag");
        std::cout << "Loading shaders..." << std::endl;
        std::cout << "  Vertex shader: " << vertPath << std::endl;
        std::cout << "  Fragment shader: " << fragPath << std::endl;
        if (!m_shader->LoadFromFiles(vertPath, fragPath)) {
            std::cerr << "Failed to load shaders!" << std::endl;
            std::cerr << "  Vertex shader: " << vertPath << std::endl;
            std::cerr << "  Fragment shader: " << fragPath << std::endl;
            m_shader.reset();  // 清除无效的着色器
            return;
        }
        std::cout << "Shaders loaded successfully!" << std::endl;
        
        // 创建测试立方体
        std::cout << "Creating test cube..." << std::endl;
        m_testCube = std::make_unique<Mesh>(Mesh::CreateCube(1.0f));
        
        std::cout << "Test cube created with " << m_testCube->GetVertexCount() << " vertices" << std::endl;
        
        // 初始化3DGS渲染器
        std::cout << "\n========== 主程序：初始化 GaussianRenderer ==========" << std::endl;
        bool initResult = m_gaussianRenderer->Initialize();
        std::cout << "========== Initialize() 返回值: " << (initResult ? "true" : "false") << " ==========\n" << std::endl;
        
        if (!initResult) {
            std::cerr << "!!! GaussianRenderer 初始化失败 !!!" << std::endl;
        }
        
        std::cout << "Initialization complete!" << std::endl;
    }

    void OnUpdate(float deltaTime) override {
        // ESC键退出
        if (GetInput().IsKeyPressed(GLFW_KEY_ESCAPE)) {
            GetWindow().SetShouldClose(true);
        }
        
        // 相机移动控制（WASD）
        if (GetInput().IsKeyDown(GLFW_KEY_W)) {
            m_camera->ProcessKeyboard(0, deltaTime); // Forward
        }
        if (GetInput().IsKeyDown(GLFW_KEY_S)) {
            m_camera->ProcessKeyboard(1, deltaTime); // Backward
        }
        if (GetInput().IsKeyDown(GLFW_KEY_A)) {
            m_camera->ProcessKeyboard(2, deltaTime); // Left
        }
        if (GetInput().IsKeyDown(GLFW_KEY_D)) {
            m_camera->ProcessKeyboard(3, deltaTime); // Right
        }
        if (GetInput().IsKeyDown(GLFW_KEY_SPACE)) {
            m_camera->ProcessKeyboard(4, deltaTime); // Up
        }
        if (GetInput().IsKeyDown(GLFW_KEY_LEFT_SHIFT)) {
            m_camera->ProcessKeyboard(5, deltaTime); // Down
        }
        
        // 鼠标控制
        auto& input = GetInput();
        if (input.IsMouseButtonDown(GLFW_MOUSE_BUTTON_LEFT)) {
            if (!m_mousePressed) {
                m_firstMouse = true;
                m_mousePressed = true;
            }
            
            auto mousePos = input.GetMousePosition();
            if (m_firstMouse) {
                m_lastMouseX = mousePos.first;
                m_lastMouseY = mousePos.second;
                m_firstMouse = false;
            }
            
            float xoffset = mousePos.first - m_lastMouseX;
            float yoffset = m_lastMouseY - mousePos.second; // 反转Y轴
            
            m_lastMouseX = mousePos.first;
            m_lastMouseY = mousePos.second;
            
            m_camera->ProcessMouseMovement(xoffset, yoffset);
        } else {
            m_mousePressed = false;
            m_firstMouse = true;
        }
        
        // 鼠标滚轮缩放
        auto scroll = input.GetScrollOffset();
        if (scroll.second != 0.0f) {
            m_camera->ProcessMouseScroll(scroll.second);
        }
        
        // 更新旋转角度（用于测试渲染）
        m_rotationAngle += deltaTime * 50.0f; // 每秒50度
        if (m_rotationAngle > 360.0f) {
            m_rotationAngle -= 360.0f;
        }
    }

    void OnRender() override {
        int width = GetWindow().GetWidth();
        int height = GetWindow().GetHeight();
        
        // 防止除零错误
        if (width <= 0 || height <= 0) {
            return;
        }
        
        // 计算3D场景的渲染区域（排除左侧面板350像素）
        const int leftPanelWidth = 350;
        int renderX = leftPanelWidth;
        int renderWidth = width - leftPanelWidth;
        int renderHeight = height;
        
        if (renderWidth <= 0 || renderHeight <= 0) {
            return;
        }
        
        float aspectRatio = static_cast<float>(renderWidth) / static_cast<float>(renderHeight);
        
        // 设置视口为右侧区域（不包括左侧面板）
        glViewport(renderX, 0, renderWidth, renderHeight);
        glDisable(GL_SCISSOR_TEST);
        
        // 清除缓冲区（必须在每次渲染前清除）
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        // 如果有3DGS数据，优先渲染3DGS
        if (m_hasGaussianData && m_gaussianCloud && !m_gaussianCloud->IsEmpty() && m_gaussianRenderer) {
            static bool firstRender = true;
            if (firstRender) {
                std::cout << "开始渲染3DGS数据..." << std::endl;
                std::cout << "  高斯点数量: " << m_gaussianCloud->GetCount() << std::endl;
                std::cout << "  相机位置: (" << m_camera->GetPosition().x << ", " 
                          << m_camera->GetPosition().y << ", " << m_camera->GetPosition().z << ")" << std::endl;
                std::cout << "  窗口大小: " << width << "x" << height << std::endl;
                firstRender = false;
            }
            
            // 确保深度测试和混合正确设置
            glEnable(GL_DEPTH_TEST);
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glDepthFunc(GL_LESS);
            
            m_gaussianRenderer->SetOpacityScale(m_opacityScale);
            m_gaussianRenderer->SetColorScale(m_colorScale);
            // 传入右侧渲染区域的尺寸（不包括左侧面板）
            m_gaussianRenderer->Render(*m_gaussianCloud, *m_camera, renderWidth, renderHeight);
        } else {
            // 否则渲染测试立方体
            if (!m_shader || !m_testCube || !m_camera) {
                return;
            }
            
            // 检查着色器是否有效
            if (!m_shader->IsValid()) {
                return;
            }
            
            // 更新模型矩阵（旋转立方体）
            m_modelMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(m_rotationAngle), glm::vec3(0.5f, 1.0f, 0.0f));
            
            // 使用着色器
            m_shader->Use();
            
            // 设置矩阵
            m_shader->SetMat4("model", m_modelMatrix);
            m_shader->SetMat4("view", m_camera->GetViewMatrix());
            m_shader->SetMat4("projection", m_camera->GetProjectionMatrix(aspectRatio));
            
            // 设置光照参数
            glm::vec3 lightPos(2.0f, 2.0f, 2.0f);
            glm::vec3 lightColor(1.0f, 1.0f, 1.0f);
            glm::vec3 objectColor(0.8f, 0.3f, 0.3f);
            
            m_shader->SetVec3("lightPos", lightPos);
            m_shader->SetVec3("viewPos", m_camera->GetPosition());
            m_shader->SetVec3("lightColor", lightColor);
            m_shader->SetVec3("objectColor", objectColor);
            
            // 绘制立方体
            m_testCube->Draw();
            
            m_shader->Unuse();
        }
        
        // 清理 OpenGL 状态，为 ImGui 渲染做准备
        glBindVertexArray(0);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
        
        // 清除 OpenGL 错误状态
        GLenum error = glGetError();
        while (error != GL_NO_ERROR) {
            error = glGetError();
        }
    }

    void OnImGuiRender() override {
        // 安全检查：确保相机已初始化
        if (!m_camera) {
            return;
        }
        
        int width = GetWindow().GetWidth();
        int height = GetWindow().GetHeight();
        
        // 安全检查：确保窗口大小有效
        if (width <= 0 || height <= 0) {
            return;
        }
        
        // 确保 ImGui 上下文有效
        if (!ImGui::GetCurrentContext()) {
            return;
        }
        
        // 顶部导航栏（菜单栏）
        if (ImGui::BeginMainMenuBar()) {
            if (ImGui::BeginMenu("文件")) {
                if (ImGui::MenuItem("导入 PLY 文件", "Ctrl+O")) {
                    std::string filePath = FileDialog::OpenFile(
                        "选择PLY文件",
                        "*.ply",
                        Application::GetResourcePath("assets/ply")
                    );
                    if (!filePath.empty()) {
                        LoadPLYFile(filePath);
                    }
                }
                if (ImGui::MenuItem("导入 OBJ 文件", "Ctrl+I")) {
                    std::string filePath = FileDialog::OpenFile(
                        "选择OBJ文件",
                        "*.obj",
                        Application::GetResourcePath("assets/models")
                    );
                    if (!filePath.empty()) {
                        std::cout << "导入 OBJ 文件: " << filePath << std::endl;
                        // TODO: 实现OBJ文件加载
                    }
                }
                ImGui::Separator();
                if (ImGui::MenuItem("导出场景", "Ctrl+S")) {
                    // TODO: 实现场景导出
                    std::cout << "导出场景..." << std::endl;
                }
                ImGui::Separator();
                if (ImGui::MenuItem("退出", "ESC")) {
                    GetWindow().SetShouldClose(true);
                }
                ImGui::EndMenu();
            }
            
            if (ImGui::BeginMenu("编辑")) {
                if (ImGui::MenuItem("撤销", "Ctrl+Z")) {
                    // TODO: 实现撤销功能
                }
                if (ImGui::MenuItem("重做", "Ctrl+Y")) {
                    // TODO: 实现重做功能
                }
                ImGui::Separator();
                if (ImGui::MenuItem("设置", "Ctrl+,,")) {
                    // TODO: 打开设置窗口
                }
                ImGui::EndMenu();
            }
            
            if (ImGui::BeginMenu("视图")) {
                if (ImGui::MenuItem("重置相机", "R")) {
                    m_camera->SetPosition(glm::vec3(0.0f, 0.0f, 5.0f));
                    m_camera->SetYaw(-90.0f);
                    m_camera->SetPitch(0.0f);
                }
                ImGui::Separator();
                static bool showSidebar = true;
                if (ImGui::MenuItem("显示侧边栏", nullptr, &showSidebar)) {
                    // 侧边栏显示状态由showSidebar控制
                }
                ImGui::EndMenu();
            }
            
            if (ImGui::BeginMenu("帮助")) {
                if (ImGui::MenuItem("操作说明")) {
                    // TODO: 显示帮助窗口
                }
                if (ImGui::MenuItem("关于")) {
                    // TODO: 显示关于对话框
                }
                ImGui::EndMenu();
            }
            
            ImGui::EndMainMenuBar();
        }
        
        // 左侧功能侧边栏
        static float sidebarWidth = 300.0f;
        float menuBarHeight = ImGui::GetFrameHeight();
        
        // 确保宽度和高度有效
        float safeWidth = (width > 0) ? static_cast<float>(width) : 800.0f;
        float safeHeight = (height > 0) ? static_cast<float>(height) : 600.0f;
        float sidebarHeight = safeHeight - menuBarHeight;
        
        // 确保高度有效
        if (sidebarHeight < 0) {
            sidebarHeight = 100.0f;
        }
        
        // 注意：不要手动设置 io.DisplaySize，ImGui_ImplGlfw_NewFrame() 会自动处理
        // 设置侧边栏位置和大小（使用 Always 以确保窗口大小改变时能更新）
        // 确保值有效
        if (menuBarHeight >= 0 && sidebarWidth > 0 && sidebarHeight > 0) {
            ImGui::SetNextWindowPos(ImVec2(0, menuBarHeight), ImGuiCond_Always);
            ImGui::SetNextWindowSize(ImVec2(sidebarWidth, sidebarHeight), ImGuiCond_Always);
        }
        
        if (!ImGui::Begin("功能面板", nullptr, 
            ImGuiWindowFlags_NoMove | 
            ImGuiWindowFlags_NoResize | 
            ImGuiWindowFlags_NoCollapse |
            ImGuiWindowFlags_NoTitleBar)) {
            ImGui::End();
            return;
        }
        
        // 渲染设置
        if (ImGui::CollapsingHeader("渲染设置", ImGuiTreeNodeFlags_DefaultOpen)) {
            static float clearColor[3] = { 0.1f, 0.1f, 0.15f };
            if (ImGui::ColorEdit3("背景颜色", clearColor)) {
                glClearColor(clearColor[0], clearColor[1], clearColor[2], 1.0f);
            }
            
            static bool depthTest = true;
            if (ImGui::Checkbox("深度测试", &depthTest)) {
                if (depthTest) glEnable(GL_DEPTH_TEST);
                else glDisable(GL_DEPTH_TEST);
            }
            
            static bool vsync = true;
            if (ImGui::Checkbox("垂直同步", &vsync)) {
                glfwSwapInterval(vsync ? 1 : 0);
            }
        }
        
        // 相机信息
        if (ImGui::CollapsingHeader("相机", ImGuiTreeNodeFlags_DefaultOpen)) {
            auto pos = m_camera->GetPosition();
            ImGui::Text("模式: %s", m_camera->GetMode() == CameraMode::FirstPerson ? "第一人称" : "轨道");
            ImGui::Text("位置: (%.2f, %.2f, %.2f)", pos.x, pos.y, pos.z);
            ImGui::Text("朝向: (%.2f, %.2f)", m_camera->GetYaw(), m_camera->GetPitch());
            ImGui::Text("FOV: %.1f", m_camera->GetFOV());
            
            if (ImGui::Button("重置相机", ImVec2(-1, 0))) {
                m_camera->SetPosition(glm::vec3(0.0f, 0.0f, 5.0f));
                m_camera->SetYaw(-90.0f);
                m_camera->SetPitch(0.0f);
            }
        }
        
        // 场景信息
        if (ImGui::CollapsingHeader("场景", ImGuiTreeNodeFlags_DefaultOpen)) {
            ImGui::Text("对象数量: 0");
            if (m_gaussianCloud) {
                ImGui::Text("高斯点数量: %zu", m_gaussianCloud->GetCount());
            } else {
                ImGui::Text("高斯点数量: 0");
            }
            ImGui::Text("网格数量: 0");
            
            ImGui::Separator();
            if (ImGui::Button("清空场景", ImVec2(-1, 0))) {
                if (m_gaussianCloud) {
                    m_gaussianCloud->Clear();
                    m_hasGaussianData = false;
                }
                std::cout << "清空场景..." << std::endl;
            }
        }
        
        // 3DGS 设置
        if (ImGui::CollapsingHeader("3DGS 设置", ImGuiTreeNodeFlags_DefaultOpen)) {
            if (ImGui::SliderFloat("不透明度缩放", &m_opacityScale, 0.1f, 5.0f)) {
                // 实时更新
            }
            
            if (ImGui::SliderFloat("颜色缩放", &m_colorScale, 0.1f, 5.0f)) {
                // 实时更新
            }
            
            ImGui::Text("提示：相机Up向量已设为(0,-1,0)");
            
            if (m_gaussianRenderer) {
                ImGui::Separator();
                ImGui::Text("排序时间: %.2f ms", m_gaussianRenderer->GetLastSortTime());
                ImGui::Text("渲染时间: %.2f ms", m_gaussianRenderer->GetLastRenderTime());
            }
        }
        
        // 帮助信息
        if (ImGui::CollapsingHeader("操作说明")) {
            ImGui::BulletText("ESC - 退出程序");
            ImGui::BulletText("WASD - 相机移动");
            ImGui::BulletText("空格/Shift - 上下移动");
            ImGui::BulletText("鼠标左键 - 旋转视角");
            ImGui::BulletText("鼠标滚轮 - 缩放");
        }
        
        ImGui::End();
        
        // 加载进度对话框
        if (m_showLoadProgress) {
            ImGui::OpenPopup("加载中...");
            if (ImGui::BeginPopupModal("加载中...", nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove)) {
                ImGui::Text("%s", m_loadStatus.c_str());
                ImGui::ProgressBar(m_loadProgress);
                ImGui::EndPopup();
            }
        }
        
        // 左下角FPS显示
        float fpsPosX = sidebarWidth + 10.0f;
        float fpsPosY = safeHeight - 30.0f;
        
        // 确保位置有效
        if (fpsPosY < 0) {
            fpsPosY = 10.0f;
        }
        
        ImGui::SetNextWindowPos(ImVec2(fpsPosX, fpsPosY), ImGuiCond_Always);
        ImGui::SetNextWindowBgAlpha(0.5f); // 半透明背景
        ImGui::Begin("FPS", nullptr, 
            ImGuiWindowFlags_NoTitleBar | 
            ImGuiWindowFlags_NoResize | 
            ImGuiWindowFlags_NoMove | 
            ImGuiWindowFlags_NoScrollbar |
            ImGuiWindowFlags_AlwaysAutoResize |
            ImGuiWindowFlags_NoInputs);
        
        ImGui::Text("%.1f FPS", GetFPS());
        
        ImGui::End();
    }

    void OnShutdown() override {
        std::cout << "Application shutting down..." << std::endl;
    }
    
private:
    void LoadPLYFile(const std::string& filePath) {
        if (!m_plyLoader || !m_gaussianCloud) {
            FileDialog::ShowMessage("错误", "PLY加载器未初始化", FileDialog::MessageType::Error);
            return;
        }
        
        m_showLoadProgress = true;
        m_loadProgress = 0.0f;
        m_loadStatus = "正在加载PLY文件...";
        
        // 清空现有数据
        m_gaussianCloud->Clear();
        
        // 加载PLY文件（带进度回调）
        bool success = m_plyLoader->LoadFromFile(filePath, *m_gaussianCloud, 
            [this](float progress) {
                m_loadProgress = progress;
            });
        
        m_showLoadProgress = false;
        
        if (success) {
            size_t gaussianCount = m_gaussianCloud->GetCount();
            m_hasGaussianData = (gaussianCount > 0);
            m_loadStatus = "加载成功！共 " + std::to_string(gaussianCount) + " 个高斯点";
            
            std::cout << "\n========== PLY文件加载成功 ==========" << std::endl;
            std::cout << "高斯点数量: " << gaussianCount << std::endl;
            
            if (gaussianCount > 0) {
                // 计算边界框并调整相机位置
                auto bbox = m_gaussianCloud->GetBoundingBox();
                auto center = bbox.GetCenter();
                auto size = bbox.GetSize();
                float maxSize = std::max({size.x, size.y, size.z});
                
                std::cout << "边界框中心: (" << center.x << ", " << center.y << ", " << center.z << ")" << std::endl;
                std::cout << "边界框大小: (" << size.x << ", " << size.y << ", " << size.z << ")" << std::endl;
                std::cout << "边界框范围: Min(" << bbox.min.x << ", " << bbox.min.y << ", " << bbox.min.z 
                          << ") Max(" << bbox.max.x << ", " << bbox.max.y << ", " << bbox.max.z << ")" << std::endl;
                std::cout << "最大尺寸: " << maxSize << std::endl;
                
                // 将相机放在场景正中间
                if (maxSize > 0.0f) {
                    // 相机位置：直接在场景中心，只在Z轴上稍微偏移以便观察
                    glm::vec3 cameraPos = center + glm::vec3(0, 0, maxSize * 0.15f);
                    m_camera->SetPosition(cameraPos);
                    m_camera->SetYaw(-90.0f);    // 朝向-Z方向（向场景中心看）
                    m_camera->SetPitch(0.0f);    // 平视
                    
                    // 使用适中的 FOV
                    m_camera->SetFOV(70.0f);
                    
                    // 设置合理的 near/far plane
                    float nearPlane = maxSize * 0.02f;  // 近平面为场景大小的2%
                    nearPlane = std::max(nearPlane, 0.3f);  // 至少0.3单位
                    m_camera->SetNearPlane(nearPlane);
                    m_camera->SetFarPlane(maxSize * 10.0f);
                    
                    std::cout << "=== 相机设置（房间正中间）===" << std::endl;
                    std::cout << "场景中心: (" << center.x << "," << center.y << "," << center.z << ")" << std::endl;
                    std::cout << "相机位置: (" << cameraPos.x << "," << cameraPos.y << "," << cameraPos.z << ")" << std::endl;
                    std::cout << "偏移量: 只在Z轴偏移 " << (maxSize * 0.15f) << " 单位" << std::endl;
                    std::cout << "Yaw: -90度, Pitch: 0度 (平视)" << std::endl;
                    std::cout << "FOV: 70度, Near: " << nearPlane << std::endl;
                } else {
                    std::cout << "警告: 边界框大小为0" << std::endl;
                }
            } else {
                std::cout << "警告: 加载成功但没有高斯点数据！" << std::endl;
            }
            std::cout << "=====================================\n" << std::endl;
            
            FileDialog::ShowMessage("成功", m_loadStatus, FileDialog::MessageType::Info);
        } else {
            m_hasGaussianData = false;
            std::string errorMsg = "加载失败: " + m_plyLoader->GetLastError();
            FileDialog::ShowMessage("错误", errorMsg, FileDialog::MessageType::Error);
        }
    }
};

int main(int argc, char* argv[]) {
    MyApplication app;

    if (!app.Initialize()) {
        std::cerr << "Failed to initialize application" << std::endl;
        return -1;
    }

    app.Run();
    app.Shutdown();

    return 0;
}
