#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>
#include <string>

struct Vertex {
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec2 TexCoord;

    Vertex(glm::vec3 pos, glm::vec3 normal = glm::vec3(0.0f), glm::vec2 texCoord = glm::vec2(0.0f))
        : Position(pos), Normal(normal), TexCoord(texCoord) {}
};

class Mesh {
public:
    Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);
    ~Mesh();

    void Draw() const;
    void DrawInstanced(unsigned int instanceCount) const;

    // 基本几何体生成
    static Mesh CreateCube(float size = 1.0f);
    static Mesh CreateSphere(float radius = 1.0f, int sectors = 36, int stacks = 18);
    static Mesh CreatePlane(float width = 1.0f, float height = 1.0f);
    static Mesh CreateQuad(float size = 1.0f);

    // 获取信息
    size_t GetVertexCount() const { return m_vertices.size(); }
    size_t GetIndexCount() const { return m_indices.size(); }

private:
    void SetupMesh();

    std::vector<Vertex> m_vertices;
    std::vector<unsigned int> m_indices;
    
    GLuint m_VAO;
    GLuint m_VBO;
    GLuint m_EBO;
};






