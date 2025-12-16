#include "Window.h"
#include <glad/glad.h>
#include <iostream>

Window::Window(int width, int height, const std::string& title)
    : m_window(nullptr)
    , m_width(width)
    , m_height(height)
    , m_title(title)
{
}

Window::~Window() {
    if (m_window) {
        glfwDestroyWindow(m_window);
    }
}

bool Window::Initialize() {
    // 设置窗口属性
#ifdef __APPLE__
    // macOS 只支持 OpenGL 4.1
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#else
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#endif
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

    // 创建窗口
    m_window = glfwCreateWindow(m_width, m_height, m_title.c_str(), nullptr, nullptr);
    if (!m_window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return false;
    }

    // 设置当前上下文
    glfwMakeContextCurrent(m_window);

    // 初始化用户数据
    m_userData.window = this;
    m_userData.inputManager = nullptr;

    // 设置回调函数
    glfwSetWindowUserPointer(m_window, &m_userData);
    glfwSetFramebufferSizeCallback(m_window, FramebufferSizeCallback);
    glfwSetWindowCloseCallback(m_window, WindowCloseCallback);

    // 启用垂直同步
    glfwSwapInterval(1);

    return true;
}

void Window::SwapBuffers() {
    if (m_window) {
        glfwSwapBuffers(m_window);
    }
}

void Window::PollEvents() {
    glfwPollEvents();
}

bool Window::ShouldClose() const {
    // 安全检查
    if (!m_window) {
        return true;
    }
    
    // 安全地检查窗口是否应该关闭
    // 直接调用 glfwWindowShouldClose，它应该能安全处理无效窗口
    return glfwWindowShouldClose(m_window) == GLFW_TRUE;
}

void Window::SetShouldClose(bool value) {
    if (m_window) {
        glfwSetWindowShouldClose(m_window, value ? GLFW_TRUE : GLFW_FALSE);
    }
}

void Window::SetResizeCallback(ResizeCallback callback) {
    m_resizeCallback = callback;
}

void Window::SetCloseCallback(CloseCallback callback) {
    m_closeCallback = callback;
}

bool Window::IsKeyPressed(int key) const {
    return m_window ? glfwGetKey(m_window, key) == GLFW_PRESS : false;
}

bool Window::IsMouseButtonPressed(int button) const {
    return m_window ? glfwGetMouseButton(m_window, button) == GLFW_PRESS : false;
}

void Window::GetCursorPos(double& x, double& y) const {
    if (m_window) {
        glfwGetCursorPos(m_window, &x, &y);
    } else {
        x = y = 0.0;
    }
}

void Window::SetCursorPos(double x, double y) {
    if (m_window) {
        glfwSetCursorPos(m_window, x, y);
    }
}

void Window::SetInputMode(int mode, int value) {
    if (m_window) {
        glfwSetInputMode(m_window, mode, value);
    }
}

void Window::FramebufferSizeCallback(GLFWwindow* window, int width, int height) {
    if (!window) {
        return;
    }
    
    WindowUserData* userData = static_cast<WindowUserData*>(glfwGetWindowUserPointer(window));
    if (!userData || !userData->window) {
        return;
    }
    
    Window* win = userData->window;
    if (!win->m_window) {
        return;
    }
    
    // 确保宽度和高度有效（最小为1，避免除零错误）
    width = (width > 0) ? width : 1;
    height = (height > 0) ? height : 1;
    
    // 只在大小真正改变时更新
    if (win->m_width != width || win->m_height != height) {
        win->m_width = width;
        win->m_height = height;
        
        // 注意：glViewport 应该在主线程的渲染循环中调用，而不是在回调中
        // 因为回调可能在非主线程中被调用，或者 OpenGL 上下文可能未激活
        // 这里只更新窗口大小，glViewport 会在渲染时调用
        
        // 安全地调用回调
        if (win->m_resizeCallback) {
            try {
                win->m_resizeCallback(width, height);
            } catch (...) {
                // 忽略回调中的异常，避免崩溃
            }
        }
    }
}

void Window::WindowCloseCallback(GLFWwindow* window) {
    if (!window) {
        return;
    }
    
    WindowUserData* userData = static_cast<WindowUserData*>(glfwGetWindowUserPointer(window));
    if (!userData || !userData->window) {
        return;
    }
    
    Window* win = userData->window;
    if (!win->m_window) {
        return;
    }
    
    if (win->m_closeCallback) {
        try {
            win->m_closeCallback();
        } catch (...) {
            // 忽略回调中的异常，避免崩溃
        }
    }
}


