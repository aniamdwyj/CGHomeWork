cmake_minimum_required(VERSION 3.15)

# 设置CMake策略版本以避免版本兼容性问题
if(POLICY CMP0077)
    cmake_policy(SET CMP0077 NEW)
endif()

# 项目名称和语言
project(FirstOGL LANGUAGES C CXX)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 为MSVC添加UTF-8支持和并行编译支持
if(MSVC)
    add_compile_options(/utf-8 /FS)
endif()

# 设置输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# 指定 include 目录
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/third_party)

# ============================================================================
# 第三方库依赖管理
# ============================================================================

# 设置CMake策略版本以避免版本兼容性问题
if(POLICY CMP0077)
    cmake_policy(SET CMP0077 NEW)
endif()
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

include(FetchContent)

# GLFW - 窗口管理
# 优先使用系统安装的 GLFW（如通过 Homebrew 安装）
find_library(GLFW_LIBRARY glfw3 PATHS /opt/homebrew/lib /usr/local/lib)
find_path(GLFW_INCLUDE_DIR GLFW/glfw3.h PATHS /opt/homebrew/include /usr/local/include)

if(GLFW_LIBRARY AND GLFW_INCLUDE_DIR)
    message(STATUS "Using system GLFW: ${GLFW_LIBRARY}")
    # 创建导入目标
    add_library(glfw UNKNOWN IMPORTED)
    set_target_properties(glfw PROPERTIES
        IMPORTED_LOCATION "${GLFW_LIBRARY}"
        INTERFACE_INCLUDE_DIRECTORIES "${GLFW_INCLUDE_DIR}"
    )
    set(GLFW_TARGET_NAME glfw)
else()
    message(STATUS "GLFW not found in system, downloading from GitHub...")
    FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG 3.4
    )
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(glfw)
    set(GLFW_TARGET_NAME glfw)
endif()

# GLM - 数学库 (header-only)
# 优先使用系统安装的 GLM（如通过 Homebrew 安装）
find_path(GLM_INCLUDE_DIR glm/glm.hpp PATHS /opt/homebrew/include /usr/local/include)
if(GLM_INCLUDE_DIR)
    message(STATUS "Using system GLM: ${GLM_INCLUDE_DIR}")
    set(glm_SOURCE_DIR ${GLM_INCLUDE_DIR})
else()
    message(STATUS "GLM not found in system, downloading from GitHub...")
    FetchContent_Declare(
        glm
        GIT_REPOSITORY https://github.com/g-truc/glm.git
        GIT_TAG 0.9.9.8
        GIT_SHALLOW TRUE
    )
    # 只填充，不配置
    FetchContent_GetProperties(glm)
    if(NOT glm_POPULATED)
        FetchContent_Populate(glm)
        set(glm_SOURCE_DIR ${glm_SOURCE_DIR} CACHE INTERNAL "GLM source directory")
    endif()
endif()

# stb_image - 图像加载 (单文件头文件库)
# 优先使用本地文件（如果存在）
if(EXISTS ${CMAKE_SOURCE_DIR}/third_party/stb/stb_image.h)
    message(STATUS "Using local stb_image.h")
    set(stb_SOURCE_DIR ${CMAKE_SOURCE_DIR}/third_party/stb)
else()
    message(STATUS "stb_image.h not found locally, downloading from GitHub...")
    FetchContent_Declare(
        stb
        GIT_REPOSITORY https://github.com/nothings/stb.git
        GIT_TAG master
        GIT_SHALLOW TRUE
    )
    FetchContent_GetProperties(stb)
    if(NOT stb_POPULATED)
        FetchContent_Populate(stb)
    endif()
endif()

# tinyobjloader - OBJ文件加载
# 使用release分支（header-only库）
FetchContent_Declare(
    tinyobjloader
    GIT_REPOSITORY https://github.com/tinyobjloader/tinyobjloader.git
    GIT_TAG release
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(tinyobjloader)

# tinyfiledialogs - 跨平台文件对话框（单文件头文件库）
# 优先使用本地文件，如果不存在则尝试下载
set(TINYFILEDIALOGS_LOCAL_PATH ${CMAKE_SOURCE_DIR}/third_party/tinyfiledialogs.h)
if(EXISTS ${TINYFILEDIALOGS_LOCAL_PATH})
    message(STATUS "Using local tinyfiledialogs.h")
    set(tinyfiledialogs_SOURCE_DIR ${CMAKE_SOURCE_DIR}/third_party)
else()
    message(STATUS "tinyfiledialogs.h not found locally, attempting to download...")
    # 尝试使用FetchContent下载
    FetchContent_Declare(
        tinyfiledialogs
        GIT_REPOSITORY https://github.com/native-toolkit/tinyfiledialogs.git
        GIT_TAG master
        GIT_SHALLOW TRUE
    )
    FetchContent_GetProperties(tinyfiledialogs)
    if(NOT tinyfiledialogs_POPULATED)
        FetchContent_Populate(tinyfiledialogs)
        # tinyfiledialogs是单文件库，头文件在根目录
        set(tinyfiledialogs_SOURCE_DIR ${tinyfiledialogs_SOURCE_DIR})
    endif()
endif()

# ImGui - UI框架
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.89
)
set(IMGUI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/third_party/imgui CACHE PATH "" FORCE)
FetchContent_MakeAvailable(imgui)

# GLAD - OpenGL加载器 (需要手动生成)
# 注意：GLAD需要从 https://glad.dav1d.de/ 生成
# 选择 OpenGL 4.6, Core profile
# 生成后放在 third_party/glad/ 目录下
set(GLAD_INCLUDE_DIR ${CMAKE_SOURCE_DIR}/third_party/glad/include)
set(GLAD_SOURCE_FILE ${CMAKE_SOURCE_DIR}/third_party/glad/src/glad.c)
if(EXISTS ${GLAD_INCLUDE_DIR}/glad/glad.h AND EXISTS ${GLAD_SOURCE_FILE})
    add_library(glad STATIC ${GLAD_SOURCE_FILE})
    set_target_properties(glad PROPERTIES
        LINKER_LANGUAGE C
    )
    target_include_directories(glad PUBLIC ${GLAD_INCLUDE_DIR})
    message(STATUS "GLAD found")
else()
    message(WARNING "GLAD not found. Please generate GLAD from https://glad.dav1d.de/ and place in third_party/glad/")
    # 创建一个空的glad目标以避免编译错误
    add_library(glad INTERFACE)
endif()

# ============================================================================
# ImGui 源文件设置
# ============================================================================

# ImGui 源文件
set(IMGUI_SOURCES
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_demo.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)

add_library(imgui_lib STATIC ${IMGUI_SOURCES})
target_include_directories(imgui_lib PUBLIC
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
)
target_link_libraries(imgui_lib PUBLIC glfw)

# ============================================================================
# 主可执行文件
# ============================================================================

# 源代码文件
set(SOURCES
    src/main.cpp
    src/Application.cpp
    src/Window.cpp
    src/InputManager.cpp
    src/Camera.cpp
    src/Shader.cpp
    src/Mesh.cpp
    src/Gaussian.cpp
    src/GaussianCloud.cpp
    src/GaussianRenderer.cpp
    src/PLYLoader.cpp
    src/OBJLoader.cpp
    src/OBJExporter.cpp
    src/SceneNode.cpp
    src/SceneObject.cpp
    src/Texture.cpp
    src/Light.cpp
    src/PostProcessor.cpp
    src/FileDialog.cpp
    third_party/tinyfiledialogs.c
)

# 创建可执行文件
add_executable(FirstOGL ${SOURCES})

# 包含目录
target_include_directories(FirstOGL PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/third_party
    ${stb_SOURCE_DIR}
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
    ${tinyfiledialogs_SOURCE_DIR}
)

# GLM包含目录（如果已获取）
if(DEFINED glm_SOURCE_DIR)
    target_include_directories(FirstOGL PRIVATE ${glm_SOURCE_DIR})
endif()

# tinyobjloader包含目录（header-only库）
if(DEFINED tinyobjloader_SOURCE_DIR)
    target_include_directories(FirstOGL PRIVATE ${tinyobjloader_SOURCE_DIR})
endif()

# 为目标添加MSVC编译选项
if(MSVC)
    target_compile_options(FirstOGL PRIVATE /utf-8 /FS)
endif()

# 链接库
target_link_libraries(FirstOGL PRIVATE
    glfw
    glad
    imgui_lib
    tinyobjloader
    # tinyfiledialogs是单文件头文件库，不需要链接
)

# 平台特定的OpenGL库
if(WIN32)
    target_link_libraries(FirstOGL PRIVATE opengl32.lib)
elseif(APPLE)
    find_library(COCOA_LIBRARY Cocoa)
    find_library(IOKIT_LIBRARY IOKit)
    find_library(COREVIDEO_LIBRARY CoreVideo)
    target_link_libraries(FirstOGL PRIVATE 
        "-framework OpenGL"
        "-framework Cocoa"
        "-framework IOKit"
        "-framework CoreVideo"
    )
elseif(UNIX)
    find_package(OpenGL REQUIRED)
    target_link_libraries(FirstOGL PRIVATE OpenGL::GL)
endif()

# 平台特定设置
if(WIN32)
    target_compile_definitions(FirstOGL PRIVATE
        _CRT_SECURE_NO_WARNINGS
        GLFW_INCLUDE_NONE
    )
elseif(APPLE)
    # macOS: 确保 GLFW 不自动包含 OpenGL 头文件（使用 GLAD）
    target_compile_definitions(FirstOGL PRIVATE
        GLFW_INCLUDE_NONE
    )
endif()

# 复制着色器文件到输出目录
file(COPY ${CMAKE_SOURCE_DIR}/shaders DESTINATION ${CMAKE_BINARY_DIR}/bin FILES_MATCHING PATTERN "*.vert" PATTERN "*.frag" PATTERN "*.geom" PATTERN "*.comp")

# 复制资源文件到输出目录
file(COPY ${CMAKE_SOURCE_DIR}/assets DESTINATION ${CMAKE_BINARY_DIR}/bin)

# 复制字体文件到输出目录（如果存在）
if(EXISTS ${CMAKE_SOURCE_DIR}/文鼎PL简报宋.ttf)
    file(COPY ${CMAKE_SOURCE_DIR}/文鼎PL简报宋.ttf DESTINATION ${CMAKE_BINARY_DIR}/bin)
endif()
