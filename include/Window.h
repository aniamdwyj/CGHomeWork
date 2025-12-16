#pragma once

#include <GLFW/glfw3.h>
#include <string>
#include <functional>

// 前向声明
class InputManager;

// 用于存储窗口用户指针的结构体
struct WindowUserData {
    class Window* window;
    InputManager* inputManager;
};

class Window {
public:
    using ResizeCallback = std::function<void(int, int)>;
    using CloseCallback = std::function<void()>;

    Window(int width, int height, const std::string& title);
    ~Window();

    bool Initialize();
    void SwapBuffers();
    void PollEvents();
    bool ShouldClose() const;
    void SetShouldClose(bool value);

    // 窗口属性
    int GetWidth() const { return m_width; }
    int GetHeight() const { return m_height; }
    GLFWwindow* GetNativeWindow() const { return m_window; }

    // 回调设置
    void SetResizeCallback(ResizeCallback callback);
    void SetCloseCallback(CloseCallback callback);

    // 输入查询
    bool IsKeyPressed(int key) const;
    bool IsMouseButtonPressed(int button) const;
    void GetCursorPos(double& x, double& y) const;
    void SetCursorPos(double x, double y);
    void SetInputMode(int mode, int value);
    
    // 获取用户数据指针
    WindowUserData* GetUserData() { return &m_userData; }

private:
    static void FramebufferSizeCallback(GLFWwindow* window, int width, int height);
    static void WindowCloseCallback(GLFWwindow* window);

    GLFWwindow* m_window;
    int m_width;
    int m_height;
    std::string m_title;
    ResizeCallback m_resizeCallback;
    CloseCallback m_closeCallback;
    WindowUserData m_userData;  // 存储用户数据
};






