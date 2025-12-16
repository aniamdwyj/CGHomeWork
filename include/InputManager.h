#pragma once

#include <GLFW/glfw3.h>
#include <unordered_map>
#include <functional>
#include <utility>

class InputManager {
public:
    using KeyCallback = std::function<void(int, int, int, int)>;
    using MouseButtonCallback = std::function<void(int, int, int)>;
    using CursorPosCallback = std::function<void(double, double)>;
    using ScrollCallback = std::function<void(double, double)>;

    InputManager();
    ~InputManager();

    void SetWindow(GLFWwindow* window);

    // 键盘输入
    // 为了兼容更直观的命名，提供 IsKeyDown 的别名
    bool IsKeyDown(int key) const { return IsKeyPressed(key); }
    bool IsKeyPressed(int key) const;
    bool IsKeyJustPressed(int key);
    bool IsKeyJustReleased(int key);
    void SetKeyCallback(KeyCallback callback);

    // 鼠标输入
    bool IsMouseButtonDown(int button) const { return IsMouseButtonPressed(button); }
    bool IsMouseButtonPressed(int button) const;
    bool IsMouseButtonJustPressed(int button);
    bool IsMouseButtonJustReleased(int button);
    void GetCursorPos(double& x, double& y) const;
    std::pair<float, float> GetMousePosition() const { return std::make_pair(static_cast<float>(m_cursorX), static_cast<float>(m_cursorY)); }
    void SetCursorPos(double x, double y);
    std::pair<float, float> GetScrollOffset() const { return std::make_pair(static_cast<float>(m_scrollX), static_cast<float>(m_scrollY)); }
    void SetMouseButtonCallback(MouseButtonCallback callback);
    void SetCursorPosCallback(CursorPosCallback callback);
    void SetScrollCallback(ScrollCallback callback);

    // 更新（每帧调用）
    void Update();

private:
    static void KeyCallbackStatic(GLFWwindow* window, int key, int scancode, int action, int mods);
    static void MouseButtonCallbackStatic(GLFWwindow* window, int button, int action, int mods);
    static void CursorPosCallbackStatic(GLFWwindow* window, double xpos, double ypos);
    static void ScrollCallbackStatic(GLFWwindow* window, double xoffset, double yoffset);

    GLFWwindow* m_window;
    std::unordered_map<int, bool> m_keyStates;
    std::unordered_map<int, bool> m_prevKeyStates;
    std::unordered_map<int, bool> m_mouseButtonStates;
    std::unordered_map<int, bool> m_prevMouseButtonStates;
    double m_cursorX;
    double m_cursorY;
    double m_scrollX;
    double m_scrollY;

    KeyCallback m_keyCallback;
    MouseButtonCallback m_mouseButtonCallback;
    CursorPosCallback m_cursorPosCallback;
    ScrollCallback m_scrollCallback;
};


