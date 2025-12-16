#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include "Shader.h"

class PostProcessor {
public:
    PostProcessor();
    ~PostProcessor();

    bool Initialize(int width, int height);
    void Resize(int width, int height);
    
    void BeginRender();
    void EndRender();
    void Render();

    void SetSSAOEnabled(bool enabled) { m_ssaoEnabled = enabled; }
    void SetTAAEnabled(bool enabled) { m_taaEnabled = enabled; }

private:
    void SetupQuad();
    void SetupFramebuffer(int width, int height);

    GLuint m_FBO;
    GLuint m_colorTexture;
    GLuint m_depthTexture;
    GLuint m_quadVAO;
    GLuint m_quadVBO;
    
    Shader m_postShader;
    
    int m_width;
    int m_height;
    
    bool m_ssaoEnabled;
    bool m_taaEnabled;
};






