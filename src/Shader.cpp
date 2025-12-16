#include "Shader.h"
#include <fstream>
#include <sstream>
#include <iostream>

Shader::Shader() : m_id(0) {
}

Shader::~Shader() {
    if (m_id != 0) {
        glDeleteProgram(m_id);
    }
}

std::string Shader::ReadFile(const std::string& filepath) {
    std::ifstream file;
    std::stringstream stream;

    file.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    try {
        file.open(filepath);
        stream << file.rdbuf();
        file.close();
        return stream.str();
    }
    catch (std::ifstream::failure& e) {
        std::cerr << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ: " << filepath << std::endl;
        return "";
    }
}

GLuint Shader::CompileShader(GLenum shaderType, const std::string& source) {
    GLuint shader = glCreateShader(shaderType);
    const char* src = source.c_str();
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);
    CheckCompileErrors(shader, shaderType == GL_VERTEX_SHADER ? "VERTEX" : 
                                      shaderType == GL_GEOMETRY_SHADER ? "GEOMETRY" : "FRAGMENT");
    return shader;
}

bool Shader::LinkProgram(GLuint vertexShader, GLuint geometryShader, GLuint fragmentShader) {
    m_id = glCreateProgram();
    
    glAttachShader(m_id, vertexShader);
    if (geometryShader != 0) {
        glAttachShader(m_id, geometryShader);
    }
    glAttachShader(m_id, fragmentShader);
    
    glLinkProgram(m_id);
    CheckCompileErrors(m_id, "PROGRAM");

    // 删除着色器对象（已链接到程序中）
    glDeleteShader(vertexShader);
    if (geometryShader != 0) {
        glDeleteShader(geometryShader);
    }
    glDeleteShader(fragmentShader);

    return m_id != 0;
}

bool Shader::LoadFromFiles(const std::string& vertexPath, const std::string& fragmentPath) {
    return LoadFromFiles(vertexPath, "", fragmentPath);
}

bool Shader::LoadFromFiles(const std::string& vertexPath, const std::string& geometryPath, const std::string& fragmentPath) {
    std::string vertexSource = ReadFile(vertexPath);
    std::string geometrySource = geometryPath.empty() ? "" : ReadFile(geometryPath);
    std::string fragmentSource = ReadFile(fragmentPath);

    if (vertexSource.empty() || fragmentSource.empty()) {
        return false;
    }

    return LoadFromSource(vertexSource, geometrySource, fragmentSource);
}

bool Shader::LoadFromSource(const std::string& vertexSource, const std::string& fragmentSource) {
    return LoadFromSource(vertexSource, "", fragmentSource);
}

bool Shader::LoadFromSource(const std::string& vertexSource, const std::string& geometrySource, const std::string& fragmentSource) {
    if (vertexSource.empty() || fragmentSource.empty()) {
        std::cerr << "ERROR::SHADER::SOURCE_EMPTY" << std::endl;
        return false;
    }

    GLuint vertexShader = CompileShader(GL_VERTEX_SHADER, vertexSource);
    GLuint geometryShader = geometrySource.empty() ? 0 : CompileShader(GL_GEOMETRY_SHADER, geometrySource);
    GLuint fragmentShader = CompileShader(GL_FRAGMENT_SHADER, fragmentSource);

    if (vertexShader == 0 || fragmentShader == 0) {
        return false;
    }

    return LinkProgram(vertexShader, geometryShader, fragmentShader);
}

void Shader::Use() const {
    glUseProgram(m_id);
}

void Shader::Unuse() const {
    glUseProgram(0);
}

GLint Shader::GetUniformLocation(const std::string& name) const {
    auto it = m_uniformLocationCache.find(name);
    if (it != m_uniformLocationCache.end()) {
        return it->second;
    }

    GLint location = glGetUniformLocation(m_id, name.c_str());
    if (location == -1) {
        std::cerr << "WARNING::SHADER::UNIFORM_NOT_FOUND: " << name << std::endl;
    }
    m_uniformLocationCache[name] = location;
    return location;
}

void Shader::SetBool(const std::string& name, bool value) const {
    glUniform1i(GetUniformLocation(name), static_cast<int>(value));
}

void Shader::SetInt(const std::string& name, int value) const {
    glUniform1i(GetUniformLocation(name), value);
}

void Shader::SetFloat(const std::string& name, float value) const {
    glUniform1f(GetUniformLocation(name), value);
}

void Shader::SetVec2(const std::string& name, const glm::vec2& value) const {
    glUniform2fv(GetUniformLocation(name), 1, glm::value_ptr(value));
}

void Shader::SetVec2(const std::string& name, float x, float y) const {
    glUniform2f(GetUniformLocation(name), x, y);
}

void Shader::SetVec3(const std::string& name, const glm::vec3& value) const {
    glUniform3fv(GetUniformLocation(name), 1, glm::value_ptr(value));
}

void Shader::SetVec3(const std::string& name, float x, float y, float z) const {
    glUniform3f(GetUniformLocation(name), x, y, z);
}

void Shader::SetVec4(const std::string& name, const glm::vec4& value) const {
    glUniform4fv(GetUniformLocation(name), 1, glm::value_ptr(value));
}

void Shader::SetVec4(const std::string& name, float x, float y, float z, float w) const {
    glUniform4f(GetUniformLocation(name), x, y, z, w);
}

void Shader::SetMat2(const std::string& name, const glm::mat2& mat) const {
    glUniformMatrix2fv(GetUniformLocation(name), 1, GL_FALSE, glm::value_ptr(mat));
}

void Shader::SetMat3(const std::string& name, const glm::mat3& mat) const {
    glUniformMatrix3fv(GetUniformLocation(name), 1, GL_FALSE, glm::value_ptr(mat));
}

void Shader::SetMat4(const std::string& name, const glm::mat4& mat) const {
    glUniformMatrix4fv(GetUniformLocation(name), 1, GL_FALSE, glm::value_ptr(mat));
}

void Shader::CheckCompileErrors(GLuint shader, const std::string& type) {
    GLint success;
    GLchar infoLog[1024];
    
    if (type != "PROGRAM") {
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(shader, 1024, nullptr, infoLog);
            std::cerr << "ERROR::SHADER_COMPILATION_ERROR of type: " << type << "\n" << infoLog << std::endl;
        }
    } else {
        glGetProgramiv(shader, GL_LINK_STATUS, &success);
        if (!success) {
            glGetProgramInfoLog(shader, 1024, nullptr, infoLog);
            std::cerr << "ERROR::PROGRAM_LINKING_ERROR of type: " << type << "\n" << infoLog << std::endl;
        }
    }
}






