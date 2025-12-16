#include "SceneObject.h"
#include <string>

SceneObject::SceneObject(const std::string& name)
    : m_node(name)
    , m_type(ObjectType::Mesh)
    , m_selected(false)
{
}

SceneObject::~SceneObject() {
}

void SceneObject::SetMesh(std::shared_ptr<Mesh> mesh) {
    m_mesh = mesh;
    m_type = ObjectType::Mesh;
}

void SceneObject::SetGaussianCloud(std::shared_ptr<GaussianCloud> cloud) {
    m_gaussianCloud = cloud;
    m_type = ObjectType::GaussianCloud;
}

void SceneObject::SetMaterial(const Material& material) {
    m_material = material;
}

void SceneObject::Render() {
    // 渲染逻辑由渲染器处理
    // 这里只是占位
}

