#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <string>
#include <unordered_map>

class Shader {
public:
    Shader();
    ~Shader();

    // 加载和编译着色器
    bool LoadFromFiles(const std::string& vertexPath, const std::string& fragmentPath);
    bool LoadFromFiles(const std::string& vertexPath, const std::string& geometryPath, const std::string& fragmentPath);
    bool LoadFromSource(const std::string& vertexSource, const std::string& fragmentSource);
    bool LoadFromSource(const std::string& vertexSource, const std::string& geometrySource, const std::string& fragmentSource);

    // 使用着色器程序
    void Use() const;
    void Unuse() const;

    // Uniform设置方法
    void SetBool(const std::string& name, bool value) const;
    void SetInt(const std::string& name, int value) const;
    void SetFloat(const std::string& name, float value) const;
    void SetVec2(const std::string& name, const glm::vec2& value) const;
    void SetVec2(const std::string& name, float x, float y) const;
    void SetVec3(const std::string& name, const glm::vec3& value) const;
    void SetVec3(const std::string& name, float x, float y, float z) const;
    void SetVec4(const std::string& name, const glm::vec4& value) const;
    void SetVec4(const std::string& name, float x, float y, float z, float w) const;
    void SetMat2(const std::string& name, const glm::mat2& mat) const;
    void SetMat3(const std::string& name, const glm::mat3& mat) const;
    void SetMat4(const std::string& name, const glm::mat4& mat) const;

    // 获取程序ID
    GLuint GetID() const { return m_id; }

    // 检查是否有效
    bool IsValid() const { return m_id != 0; }

private:
    GLuint m_id;
    mutable std::unordered_map<std::string, GLint> m_uniformLocationCache;

    // 辅助方法
    std::string ReadFile(const std::string& filepath);
    GLuint CompileShader(GLenum shaderType, const std::string& source);
    bool LinkProgram(GLuint vertexShader, GLuint geometryShader, GLuint fragmentShader);
    GLint GetUniformLocation(const std::string& name) const;
    void CheckCompileErrors(GLuint shader, const std::string& type);
};






