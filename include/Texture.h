#pragma once

#include <glad/glad.h>
#include <string>

class Texture {
public:
    Texture();
    ~Texture();

    bool LoadFromFile(const std::string& filepath);
    void Bind(unsigned int slot = 0) const;
    void Unbind() const;
    
    GLuint GetID() const { return m_id; }
    int GetWidth() const { return m_width; }
    int GetHeight() const { return m_height; }
    bool IsValid() const { return m_id != 0; }

private:
    GLuint m_id;
    int m_width;
    int m_height;
    int m_channels;
};






