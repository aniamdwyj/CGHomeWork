# 3DGS渲染与场景漫游项目

这是一个基于现代OpenGL的3D Gaussian Splatting（3DGS）渲染系统，支持场景漫游、OBJ导入导出、高级光照和交互功能。

## 功能特性

- **3DGS渲染**: 完整的3D Gaussian Splatting渲染管线
- **场景管理**: 场景图系统，支持对象层次结构
- **模型加载**: 支持PLY格式的3DGS数据和OBJ格式的3D模型
- **相机系统**: 第一人称和轨道相机模式
- **PBR光照**: 基于物理的渲染
- **后处理**: 支持多种后处理效果

## 构建要求

- CMake 3.10+
- C++17编译器
- OpenGL 4.6支持
- Windows/Linux

## 构建步骤

1. 生成GLAD文件：
   - 访问 https://glad.dav1d.de/
   - 选择 OpenGL 4.6, Core profile
   - 下载并解压到 `third_party/glad/` 目录

2. 配置CMake：
```bash
mkdir build
cd build
cmake ..
```

3. 编译：
```bash
cmake --build .
```

## 项目结构

- `src/`: 源代码目录
- `include/`: 头文件目录
- `shaders/`: 着色器代码
- `assets/`: 资源文件
- `third_party/`: 第三方库

## 使用说明

运行程序后：
- WASD: 移动相机
- QE: 上下移动
- 鼠标: 旋转视角
- ESC: 退出

## 依赖库

- GLFW 3.4
- GLAD
- GLM 0.9.9
- stb_image
- tinyobjloader 2.0.0
- ImGui 1.89

## 许可证

本项目用于教育目的。

