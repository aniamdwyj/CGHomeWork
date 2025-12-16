#include "Application.h"
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <io.h>
#elif defined(__APPLE__)
#include <mach-o/dyld.h>
#include <limits.h>
#endif
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <iostream>
#include <chrono>
#include <fstream>
#include <string>
#include <vector>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#include <limits.h>
#include <filesystem>
#elif defined(__linux__)
#include <unistd.h>
#include <filesystem>
#endif

Application::Application(int width, int height, const std::string& title)
    : m_deltaTime(0.0f)
    , m_fps(0.0f)
    , m_frameCount(0)
    , m_imguiInitialized(false)
{
    m_window = std::make_unique<Window>(width, height, title);
    m_inputManager = std::make_unique<InputManager>();
}

Application::~Application() {
    Shutdown();
}

bool Application::Initialize() {
    // 初始化GLFW
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return false;
    }

    // 创建窗口
    if (!m_window->Initialize()) {
        std::cerr << "Failed to initialize window" << std::endl;
        glfwTerminate();
        return false;
    }

    // 初始化GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return false;
    }

    // 设置输入管理器
    m_inputManager->SetWindow(m_window->GetNativeWindow());

    // 初始化时间
    m_lastFrameTime = std::chrono::high_resolution_clock::now();
    m_fpsUpdateTime = m_lastFrameTime;

    // 输出OpenGL信息
    std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
    std::cout << "OpenGL Vendor: " << glGetString(GL_VENDOR) << std::endl;
    std::cout << "OpenGL Renderer: " << glGetString(GL_RENDERER) << std::endl;

    // 设置OpenGL状态
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);

    // 初始化ImGui
    if (!InitializeImGui()) {
        std::cerr << "Failed to initialize ImGui" << std::endl;
        return false;
    }

    // 调用用户初始化
    OnInitialize();

    return true;
}

void Application::Run() {
    std::cout << "Entering main loop..." << std::endl;
    int frameCount = 0;
    
    // 安全检查：确保窗口有效
    if (!m_window) {
        std::cerr << "ERROR: Window is null, cannot run!" << std::endl;
        return;
    }
    
    // 使用局部变量保存窗口指针，避免在循环中重复解引用
    Window* windowPtr = m_window.get();
    if (!windowPtr) {
        std::cerr << "ERROR: Window pointer is null!" << std::endl;
        return;
    }
    
    while (true) {
        // 在循环开始时检查窗口指针
        if (frameCount == 2) {
            std::cout << "DEBUG: Starting iteration " << (frameCount + 1) << std::endl;
        }
        
        if (frameCount == 3) {
            std::cout << "DEBUG: ============ ITERATION 4 STARTING ============" << std::endl;
        }
        
        if (!m_window) {
            std::cerr << "Window became null during loop!" << std::endl;
            break;
        }
        
        if (frameCount == 2) {
            std::cout << "DEBUG: m_window is valid" << std::endl;
        }
        
        windowPtr = m_window.get();
        if (!windowPtr) {
            std::cerr << "Window pointer became null during loop!" << std::endl;
            break;
        }
        
        if (frameCount == 2) {
            std::cout << "DEBUG: windowPtr obtained: " << windowPtr << std::endl;
        }
        
        // 检查窗口是否应该关闭
        bool shouldClose = false;
        if (frameCount == 2) {
            std::cout << "DEBUG: About to call ShouldClose()..." << std::endl;
        }
        
        try {
            shouldClose = windowPtr->ShouldClose();
        } catch (...) {
            std::cerr << "Exception in ShouldClose()!" << std::endl;
            break;
        }
        
        if (frameCount == 2) {
            std::cout << "DEBUG: ShouldClose() returned: " << shouldClose << std::endl;
        }
        
        if (shouldClose) {
            std::cout << "Window should close, exiting loop." << std::endl;
            break;
        }
        
        frameCount++;
        if (frameCount == 3) {
            std::cout << "DEBUG: frameCount incremented to 3" << std::endl;
        }
        if (frameCount == 1) {
            std::cout << "First frame starting..." << std::endl;
        }
        if (frameCount == 3) {
            std::cout << "Third frame starting..." << std::endl;
        }
        
        // 更新时间
        if (frameCount == 3) {
            std::cout << "Third frame - Updating delta time..." << std::endl;
        }
        UpdateDeltaTime();
        
        if (frameCount == 3) {
            std::cout << "Third frame - Updating FPS..." << std::endl;
        }
        UpdateFPS();

        if (frameCount == 3) {
            std::cout << "Third frame - Getting window size..." << std::endl;
        }
        
        // 确保窗口大小有效
        if (!windowPtr) {
            std::cerr << "ERROR: windowPtr is null when getting window size!" << std::endl;
            break;
        }
        int width = windowPtr->GetWidth();
        int height = windowPtr->GetHeight();
        
        if (frameCount == 3) {
            std::cout << "Third frame - Window size: " << width << "x" << height << std::endl;
        }
        if (width <= 0 || height <= 0) {
            // 如果窗口大小无效，只处理事件，跳过渲染
            if (windowPtr) {
                windowPtr->PollEvents();
            }
            continue;
        }
        
        if (frameCount == 1) {
            std::cout << "Window size: " << width << "x" << height << std::endl;
        }
        
        if (frameCount == 3) {
            std::cout << "Third frame - About to update input manager..." << std::endl;
        }
        
        // 处理输入
        if (frameCount == 3) {
            std::cout << "Third frame - Calling m_inputManager->Update()..." << std::endl;
        }
        m_inputManager->Update();
        
           if (frameCount == 3) {
               std::cout << "Third frame - Calling windowPtr->PollEvents()..." << std::endl;
           }
           if (windowPtr) {
               windowPtr->PollEvents();
           } else {
               std::cerr << "ERROR: windowPtr is null when polling events!" << std::endl;
               break;
           }

        if (frameCount <= 2) {
            std::cout << "Frame " << frameCount << " - Starting ImGui frame..." << std::endl;
        }
        
        // 开始新的ImGui帧
        BeginImGuiFrame();

        if (frameCount <= 2) {
            std::cout << "Frame " << frameCount << " - Calling OnUpdate..." << std::endl;
        }
        
        // 更新
        OnUpdate(m_deltaTime);

        if (frameCount <= 2) {
            std::cout << "Frame " << frameCount << " - Setting viewport..." << std::endl;
        }
        
        // 渲染
        // 注意：视口设置应该在 OnRender() 中处理，这里不设置
        // glViewport(0, 0, width, height);  // 注释掉，让 OnRender() 自己设置
        
        if (frameCount <= 2) {
            std::cout << "Frame " << frameCount << " - Clearing buffers..." << std::endl;
        }
        
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        if (frameCount <= 2) {
            std::cout << "Frame " << frameCount << " - Calling OnRender..." << std::endl;
        }
        
        OnRender();

        if (frameCount <= 2) {
            std::cout << "Frame " << frameCount << " - Calling OnImGuiRender..." << std::endl;
        }
        
        // 渲染ImGui
        OnImGuiRender();
        
        if (frameCount <= 2) {
            std::cout << "Frame " << frameCount << " - Ending ImGui frame..." << std::endl;
        }
        
        EndImGuiFrame();

        if (frameCount <= 2) {
            std::cout << "Frame " << frameCount << " - Swapping buffers..." << std::endl;
        }
        
           // 交换缓冲区
           if (windowPtr) {
               windowPtr->SwapBuffers();
           } else {
               std::cerr << "ERROR: windowPtr is null when swapping buffers!" << std::endl;
               break;
           }
        
        if (frameCount <= 2) {
            std::cout << "Frame " << frameCount << " completed successfully!" << std::endl;
        }
        
        // 检查窗口是否应该关闭
        if (frameCount == 3) {
            std::cout << "Checking window state before next iteration..." << std::endl;
            if (windowPtr) {
                bool shouldClose = windowPtr->ShouldClose();
                std::cout << "Window should close: " << (shouldClose ? "true" : "false") << std::endl;
            } else {
                std::cout << "ERROR: windowPtr is null!" << std::endl;
            }
        }
        
        // 在循环结束前检查窗口状态
        if (frameCount == 3) {
            std::cout << "About to check while condition..." << std::endl;
            std::cout << "DEBUG: Frame 3 completed, about to return to while loop" << std::endl;
            std::cout << "DEBUG: windowPtr = " << windowPtr << std::endl;
            std::cout << "DEBUG: m_window.get() = " << m_window.get() << std::endl;
        }
        
        if (frameCount == 3) {
            std::cout << "DEBUG: Reached end of loop body" << std::endl;
        }
    }
    
    std::cout << "DEBUG: Exited while loop normally" << std::endl;
    
    std::cout << "Main loop exited." << std::endl;
}

void Application::Shutdown() {
    OnShutdown();
    
    // 清理ImGui（只有在成功初始化后才关闭）
    if (m_imguiInitialized) {
        ShutdownImGui();
    }
    
    if (m_window) {
        m_window.reset();
    }
    
    glfwTerminate();
}

void Application::UpdateDeltaTime() {
    auto currentTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(currentTime - m_lastFrameTime);
    m_deltaTime = duration.count() / 1000000.0f;
    m_lastFrameTime = currentTime;
}

void Application::UpdateFPS() {
    m_frameCount++;
    auto currentTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - m_fpsUpdateTime);
    
    if (duration.count() >= 1000) {
        m_fps = m_frameCount * 1000.0f / duration.count();
        m_frameCount = 0;
        m_fpsUpdateTime = currentTime;
    }
}

bool Application::InitializeImGui() {
    // 设置ImGui上下文
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;  // 启用键盘控制

    // 设置ImGui风格
    ImGui::StyleColorsDark();

    // 获取可执行文件所在目录
    std::string exeDir;
#ifdef _WIN32
    char exePath[MAX_PATH];
    GetModuleFileNameA(NULL, exePath, MAX_PATH);
    exeDir = std::string(exePath);
    size_t lastSlash = exeDir.find_last_of("\\/");
    if (lastSlash != std::string::npos) {
        exeDir = exeDir.substr(0, lastSlash);
    }
#elif defined(__APPLE__)
    char exePath[PATH_MAX];
    uint32_t size = sizeof(exePath);
    if (_NSGetExecutablePath(exePath, &size) == 0) {
        std::filesystem::path path(exePath);
        exeDir = path.parent_path().string();
    } else {
        exeDir = ".";  // 如果获取失败，使用当前目录
    }
#else
    // Linux: 使用 /proc/self/exe
    char exePath[PATH_MAX];
    ssize_t len = readlink("/proc/self/exe", exePath, sizeof(exePath) - 1);
    if (len != -1) {
        exePath[len] = '\0';
        std::filesystem::path path(exePath);
        exeDir = path.parent_path().string();
    } else {
        exeDir = ".";
    }
#endif

    // 加载中文字体（必须在 ImGui_ImplOpenGL3_Init 之前）
    // 尝试多个可能的路径（使用宽字符处理中文路径）
    const wchar_t* fontPathsW[] = {
        L"文鼎PL简报宋.ttf",                    // 当前目录
        L"../../../../文鼎PL简报宋.ttf",        // 从 build/bin/Debug 向上
        L"../../../文鼎PL简报宋.ttf",           // 从 build/bin 向上
        L"../../文鼎PL简报宋.ttf",              // 从 build 向上
        L"../文鼎PL简报宋.ttf",                 // 从 bin/Debug 向上
    };
    
    ImFont* chineseFont = nullptr;
    
#ifdef _WIN32
    // Windows: 使用宽字符路径处理中文文件名
    for (const wchar_t* fontPathW : fontPathsW) {
        // 检查文件是否存在（使用宽字符API）
        if (_waccess(fontPathW, 0) != 0) {
            continue;
        }
        
        // 将宽字符路径转换为UTF-8
        int size_needed = WideCharToMultiByte(CP_UTF8, 0, fontPathW, -1, NULL, 0, NULL, NULL);
        std::string fontPathUtf8(size_needed, 0);
        WideCharToMultiByte(CP_UTF8, 0, fontPathW, -1, &fontPathUtf8[0], size_needed, NULL, NULL);
        fontPathUtf8.resize(size_needed - 1); // 移除末尾的null字符
        
        // 加载字体
        chineseFont = io.Fonts->AddFontFromFileTTF(
            fontPathUtf8.c_str(),
            18.0f,
            nullptr,
            io.Fonts->GetGlyphRangesChineseFull()
        );
        if (chineseFont != nullptr) {
            std::cout << "成功加载中文字体: " << fontPathUtf8 << std::endl;
            io.FontDefault = chineseFont;
            break;
        }
    }
#else
    // 非Windows系统：使用普通路径
    // 构建基于可执行文件目录的路径列表
    std::vector<std::string> fontPaths;
    
    // 可执行文件所在目录（最优先）
    if (!exeDir.empty() && exeDir != ".") {
        fontPaths.push_back(exeDir + "/文鼎PL简报宋.ttf");
        fontPaths.push_back(exeDir + "/../文鼎PL简报宋.ttf");
        fontPaths.push_back(exeDir + "/../../文鼎PL简报宋.ttf");
    }
    
    // 当前工作目录（作为后备）
    fontPaths.push_back("文鼎PL简报宋.ttf");
    fontPaths.push_back("../文鼎PL简报宋.ttf");
    fontPaths.push_back("../../文鼎PL简报宋.ttf");
    
    for (const std::string& fontPath : fontPaths) {
        std::ifstream file(fontPath);
        if (!file.good()) {
            file.close();
            continue;
        }
        file.close();
        
        chineseFont = io.Fonts->AddFontFromFileTTF(
            fontPath.c_str(),
            18.0f,
            nullptr,
            io.Fonts->GetGlyphRangesChineseFull()
        );
        if (chineseFont != nullptr) {
            std::cout << "成功加载中文字体: " << fontPath << std::endl;
            io.FontDefault = chineseFont;
            break;
        } else {
            std::cerr << "警告: 无法从路径加载字体: " << fontPath << std::endl;
        }
    }
#endif
    
    if (chineseFont == nullptr) {
        std::cerr << "警告: 无法加载中文字体文件，将使用默认字体" << std::endl;
        std::cerr << "请确保字体文件 '文鼎PL简报宋.ttf' 在项目根目录下" << std::endl;
    }

    // 初始化ImGui GLFW和OpenGL3绑定（在字体加载之后）
    if (!ImGui_ImplGlfw_InitForOpenGL(m_window->GetNativeWindow(), true)) {
        return false;
    }
    
    // macOS 只支持 OpenGL 4.1，所以使用 #version 410
#ifdef __APPLE__
    const char* glsl_version = "#version 410";
#else
    const char* glsl_version = "#version 460";
#endif
    
    if (!ImGui_ImplOpenGL3_Init(glsl_version)) {
        return false;
    }
    
    m_imguiInitialized = true;

    return true;
}

void Application::ShutdownImGui() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void Application::BeginImGuiFrame() {
    // 确保 ImGui 上下文有效
    if (!ImGui::GetCurrentContext()) {
        return;
    }
    
    // 确保窗口大小有效
    int width = m_window->GetWidth();
    int height = m_window->GetHeight();
    if (width <= 0 || height <= 0) {
        // 即使窗口大小无效，也要调用 NewFrame，否则 ImGui 状态会不一致
        width = 1;
        height = 1;
    }
    
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void Application::EndImGuiFrame() {
    // 确保 ImGui 上下文有效
    if (!ImGui::GetCurrentContext()) {
        return;
    }
    
    ImGui::Render();
    
    // 安全检查：确保 DrawData 有效且窗口大小有效
    ImDrawData* drawData = ImGui::GetDrawData();
    if (drawData != nullptr && drawData->Valid && drawData->CmdListsCount > 0) {
        int width = m_window->GetWidth();
        int height = m_window->GetHeight();
        if (width > 0 && height > 0) {
            // 清除之前的 OpenGL 错误（避免错误累积）
            GLenum error = glGetError();
            while (error != GL_NO_ERROR) {
                error = glGetError();
            }
            
            // 确保在正确的 OpenGL 上下文中
            // 在 macOS 上，需要确保上下文是当前的
            glfwMakeContextCurrent(m_window->GetNativeWindow());
            
            ImGui_ImplOpenGL3_RenderDrawData(drawData);
            
            // 检查 OpenGL 错误（只报告一次，避免日志泛滥）
            error = glGetError();
            if (error != GL_NO_ERROR) {
                static bool errorReported = false;
                if (!errorReported) {
                    std::cerr << "OpenGL error after ImGui render: " << error << std::endl;
                    errorReported = true;
                }
            }
        }
    }
}

std::string Application::GetResourcePath(const std::string& relativePath) {
    // 获取可执行文件所在目录
    static std::string exeDir;
    static bool exeDirInitialized = false;
    
    if (!exeDirInitialized) {
#ifdef _WIN32
        char exePath[MAX_PATH];
        GetModuleFileNameA(NULL, exePath, MAX_PATH);
        exeDir = std::string(exePath);
        size_t lastSlash = exeDir.find_last_of("\\/");
        if (lastSlash != std::string::npos) {
            exeDir = exeDir.substr(0, lastSlash);
        }
#elif defined(__APPLE__)
        char exePath[PATH_MAX];
        uint32_t size = sizeof(exePath);
        if (_NSGetExecutablePath(exePath, &size) == 0) {
            std::filesystem::path path(exePath);
            exeDir = path.parent_path().string();
        } else {
            exeDir = ".";  // 如果获取失败，使用当前目录
        }
#else
        // Linux: 使用 /proc/self/exe
        char exePath[PATH_MAX];
        ssize_t len = readlink("/proc/self/exe", exePath, sizeof(exePath) - 1);
        if (len != -1) {
            exePath[len] = '\0';
            std::filesystem::path path(exePath);
            exeDir = path.parent_path().string();
        } else {
            exeDir = ".";
        }
#endif
        exeDirInitialized = true;
    }
    
    // 尝试多个可能的路径
    std::vector<std::string> paths;
    
    // 可执行文件所在目录
    if (!exeDir.empty() && exeDir != ".") {
        paths.push_back(exeDir + "/" + relativePath);
        paths.push_back(exeDir + "/../" + relativePath);
    }
    
    // 当前工作目录（作为后备）
    paths.push_back(relativePath);
    paths.push_back("../" + relativePath);
    paths.push_back("../../" + relativePath);
    
    // 检查文件是否存在
    for (const std::string& path : paths) {
        std::ifstream file(path);
        if (file.good()) {
            file.close();
            return path;
        }
        file.close();
    }
    
    // 如果都找不到，返回原始路径（让调用者处理错误）
    return relativePath;
}




