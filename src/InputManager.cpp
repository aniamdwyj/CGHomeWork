#include "InputManager.h"
#include "Window.h"
#include <iostream>

InputManager::InputManager()
    : m_window(nullptr)
    , m_cursorX(0.0)
    , m_cursorY(0.0)
    , m_scrollX(0.0)
    , m_scrollY(0.0)
{
}

InputManager::~InputManager() {
}

void InputManager::SetWindow(GLFWwindow* window) {
    m_window = window;
    if (m_window) {
        // 获取用户数据并设置 InputManager 指针
        WindowUserData* userData = static_cast<WindowUserData*>(glfwGetWindowUserPointer(m_window));
        if (userData) {
            userData->inputManager = this;
        }
        
        // 设置回调函数
        glfwSetKeyCallback(m_window, KeyCallbackStatic);
        glfwSetMouseButtonCallback(m_window, MouseButtonCallbackStatic);
        glfwSetCursorPosCallback(m_window, CursorPosCallbackStatic);
        glfwSetScrollCallback(m_window, ScrollCallbackStatic);
    }
}

bool InputManager::IsKeyPressed(int key) const {
    if (!m_window) return false;
    return glfwGetKey(m_window, key) == GLFW_PRESS;
}

bool InputManager::IsKeyJustPressed(int key) {
    bool current = IsKeyPressed(key);
    bool prev = m_prevKeyStates[key];
    return current && !prev;
}

bool InputManager::IsKeyJustReleased(int key) {
    bool current = IsKeyPressed(key);
    bool prev = m_prevKeyStates[key];
    return !current && prev;
}

void InputManager::SetKeyCallback(KeyCallback callback) {
    m_keyCallback = callback;
}

bool InputManager::IsMouseButtonPressed(int button) const {
    if (!m_window) return false;
    return glfwGetMouseButton(m_window, button) == GLFW_PRESS;
}

bool InputManager::IsMouseButtonJustPressed(int button) {
    bool current = IsMouseButtonPressed(button);
    bool prev = m_prevMouseButtonStates[button];
    return current && !prev;
}

bool InputManager::IsMouseButtonJustReleased(int button) {
    bool current = IsMouseButtonPressed(button);
    bool prev = m_prevMouseButtonStates[button];
    return !current && prev;
}

void InputManager::GetCursorPos(double& x, double& y) const {
    x = m_cursorX;
    y = m_cursorY;
}

void InputManager::SetCursorPos(double x, double y) {
    if (m_window) {
        glfwSetCursorPos(m_window, x, y);
        m_cursorX = x;
        m_cursorY = y;
    }
}

void InputManager::SetMouseButtonCallback(MouseButtonCallback callback) {
    m_mouseButtonCallback = callback;
}

void InputManager::SetCursorPosCallback(CursorPosCallback callback) {
    m_cursorPosCallback = callback;
}

void InputManager::SetScrollCallback(ScrollCallback callback) {
    m_scrollCallback = callback;
}

void InputManager::Update() {
    // 安全检查
    if (!m_window) {
        return;
    }
    
    // 保存上一帧的状态
    m_prevKeyStates = m_keyStates;
    m_prevMouseButtonStates = m_mouseButtonStates;

    // 重置滚轮偏移（每帧清零）
    m_scrollX = 0.0;
    m_scrollY = 0.0;

    // 更新当前状态
    // 注意：GLFW_KEY_LAST 和 GLFW_MOUSE_BUTTON_LAST 可能很大，需要限制范围
    for (int key = GLFW_KEY_SPACE; key <= GLFW_KEY_LAST && key < 512; ++key) {
        m_keyStates[key] = glfwGetKey(m_window, key) == GLFW_PRESS;
    }
    for (int button = GLFW_MOUSE_BUTTON_1; button <= GLFW_MOUSE_BUTTON_LAST && button < 16; ++button) {
        m_mouseButtonStates[button] = glfwGetMouseButton(m_window, button) == GLFW_PRESS;
    }
}

void InputManager::KeyCallbackStatic(GLFWwindow* window, int key, int scancode, int action, int mods) {
    WindowUserData* userData = static_cast<WindowUserData*>(glfwGetWindowUserPointer(window));
    if (userData && userData->inputManager && userData->inputManager->m_keyCallback) {
        userData->inputManager->m_keyCallback(key, scancode, action, mods);
    }
}

void InputManager::MouseButtonCallbackStatic(GLFWwindow* window, int button, int action, int mods) {
    WindowUserData* userData = static_cast<WindowUserData*>(glfwGetWindowUserPointer(window));
    if (userData && userData->inputManager && userData->inputManager->m_mouseButtonCallback) {
        userData->inputManager->m_mouseButtonCallback(button, action, mods);
    }
}

void InputManager::CursorPosCallbackStatic(GLFWwindow* window, double xpos, double ypos) {
    WindowUserData* userData = static_cast<WindowUserData*>(glfwGetWindowUserPointer(window));
    if (userData && userData->inputManager) {
        userData->inputManager->m_cursorX = xpos;
        userData->inputManager->m_cursorY = ypos;
        if (userData->inputManager->m_cursorPosCallback) {
            userData->inputManager->m_cursorPosCallback(xpos, ypos);
        }
    }
}

void InputManager::ScrollCallbackStatic(GLFWwindow* window, double xoffset, double yoffset) {
    WindowUserData* userData = static_cast<WindowUserData*>(glfwGetWindowUserPointer(window));
    if (userData && userData->inputManager) {
        userData->inputManager->m_scrollX = xoffset;
        userData->inputManager->m_scrollY = yoffset;
        if (userData->inputManager->m_scrollCallback) {
            userData->inputManager->m_scrollCallback(xoffset, yoffset);
        }
    }
}


