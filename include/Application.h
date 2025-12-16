#pragma once

#include "Window.h"
#include "InputManager.h"
#include <memory>
#include <chrono>

class Application {
public:
    Application(int width = 800, int height = 600, const std::string& title = "3DGS Renderer");
    virtual ~Application();

    bool Initialize();
    void Run();
    void Shutdown();

    // 生命周期方法（子类可重写）
    virtual void OnInitialize() {}
    virtual void OnUpdate(float deltaTime) {}
    virtual void OnRender() {}
    virtual void OnImGuiRender() {}  // 新增：ImGui渲染回调
    virtual void OnShutdown() {}

    // 访问器
    Window& GetWindow() { return *m_window; }
    InputManager& GetInput() { return *m_inputManager; }
    float GetDeltaTime() const { return m_deltaTime; }
    float GetFPS() const { return m_fps; }
    
    // 获取资源文件路径（基于可执行文件目录）
    static std::string GetResourcePath(const std::string& relativePath);

protected:
    std::unique_ptr<Window> m_window;
    std::unique_ptr<InputManager> m_inputManager;

private:
    bool InitializeImGui();
    void ShutdownImGui();
    void BeginImGuiFrame();
    void EndImGuiFrame();
    
    void UpdateDeltaTime();
    void UpdateFPS();

    bool m_imguiInitialized;  // 标记ImGui是否已成功初始化
    float m_deltaTime;
    float m_fps;
    std::chrono::high_resolution_clock::time_point m_lastFrameTime;
    std::chrono::high_resolution_clock::time_point m_fpsUpdateTime;
    int m_frameCount;
};




