#include "OBJLoader.h"
#include "tiny_obj_loader.h"
#include <iostream>
#include <unordered_map>

OBJLoader::OBJLoader() {
}

OBJLoader::~OBJLoader() {
}

bool OBJLoader::LoadFromFile(const std::string& filepath, std::vector<std::shared_ptr<Mesh>>& meshes, std::vector<Material>& materials) {
    tinyobj::ObjReader reader;
    tinyobj::ObjReaderConfig config;
    config.mtl_search_path = ""; // 可以设置材质搜索路径

    if (!reader.ParseFromFile(filepath, config)) {
        if (!reader.Error().empty()) {
            m_lastError = "TinyObjReader: " + reader.Error();
        }
        return false;
    }

    if (!reader.Warning().empty()) {
        std::cout << "TinyObjReader: " << reader.Warning() << std::endl;
    }

    auto& attrib = reader.GetAttrib();
    auto& shapes = reader.GetShapes();
    auto& objMaterials = reader.GetMaterials();

    // 加载材质
    materials.clear();
    for (const auto& mat : objMaterials) {
        Material material;
        material.name = mat.name;
        material.ambient = glm::vec3(mat.ambient[0], mat.ambient[1], mat.ambient[2]);
        material.diffuse = glm::vec3(mat.diffuse[0], mat.diffuse[1], mat.diffuse[2]);
        material.specular = glm::vec3(mat.specular[0], mat.specular[1], mat.specular[2]);
        material.shininess = mat.shininess;
        material.diffuseTexture = mat.diffuse_texname;
        material.normalTexture = mat.normal_texname;
        materials.push_back(material);
    }

    // 加载网格
    meshes.clear();
    for (const auto& shape : shapes) {
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;
        std::unordered_map<std::string, unsigned int> vertexMap;

        size_t indexOffset = 0;
        for (size_t f = 0; f < shape.mesh.num_face_vertices.size(); f++) {
            int fv = shape.mesh.num_face_vertices[f];

            for (size_t v = 0; v < fv; v++) {
                tinyobj::index_t idx = shape.mesh.indices[indexOffset + v];

                // 顶点位置
                tinyobj::real_t vx = attrib.vertices[3 * idx.vertex_index + 0];
                tinyobj::real_t vy = attrib.vertices[3 * idx.vertex_index + 1];
                tinyobj::real_t vz = attrib.vertices[3 * idx.vertex_index + 2];

                // 法线
                tinyobj::real_t nx = 0.0f, ny = 0.0f, nz = 0.0f;
                if (idx.normal_index >= 0) {
                    nx = attrib.normals[3 * idx.normal_index + 0];
                    ny = attrib.normals[3 * idx.normal_index + 1];
                    nz = attrib.normals[3 * idx.normal_index + 2];
                }

                // 纹理坐标
                tinyobj::real_t tx = 0.0f, ty = 0.0f;
                if (idx.texcoord_index >= 0) {
                    tx = attrib.texcoords[2 * idx.texcoord_index + 0];
                    ty = attrib.texcoords[2 * idx.texcoord_index + 1];
                }

                Vertex vertex(
                    glm::vec3(vx, vy, vz),
                    glm::vec3(nx, ny, nz),
                    glm::vec2(tx, ty)
                );

                // 检查是否已存在相同顶点
                std::string vertexKey = std::to_string(idx.vertex_index) + "_" +
                                       std::to_string(idx.normal_index) + "_" +
                                       std::to_string(idx.texcoord_index);
                
                unsigned int vertexIndex;
                auto it = vertexMap.find(vertexKey);
                if (it != vertexMap.end()) {
                    vertexIndex = it->second;
                } else {
                    vertexIndex = static_cast<unsigned int>(vertices.size());
                    vertices.push_back(vertex);
                    vertexMap[vertexKey] = vertexIndex;
                }

                indices.push_back(vertexIndex);
            }
            indexOffset += fv;
        }

        // 如果没有法线，计算它们
        if (attrib.normals.empty()) {
            // 计算面法线
            for (size_t i = 0; i < indices.size(); i += 3) {
                Vertex& v0 = vertices[indices[i]];
                Vertex& v1 = vertices[indices[i + 1]];
                Vertex& v2 = vertices[indices[i + 2]];

                glm::vec3 edge1 = v1.Position - v0.Position;
                glm::vec3 edge2 = v2.Position - v0.Position;
                glm::vec3 normal = glm::normalize(glm::cross(edge1, edge2));

                v0.Normal += normal;
                v1.Normal += normal;
                v2.Normal += normal;
            }

            // 归一化法线
            for (auto& v : vertices) {
                v.Normal = glm::normalize(v.Normal);
            }
        }

        if (!vertices.empty()) {
            meshes.push_back(std::make_shared<Mesh>(vertices, indices));
        }
    }

    return true;
}


