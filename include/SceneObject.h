#pragma once

#include "SceneNode.h"
#include "Mesh.h"
#include "GaussianCloud.h"
#include "Material.h"
#include <string>
#include <memory>

enum class ObjectType {
    Mesh,
    GaussianCloud
};

class SceneObject {
public:
    SceneObject(const std::string& name = "Object");
    ~SceneObject();

    // 对象类型
    void SetMesh(std::shared_ptr<Mesh> mesh);
    void SetGaussianCloud(std::shared_ptr<GaussianCloud> cloud);
    ObjectType GetType() const { return m_type; }

    // 材质
    void SetMaterial(const Material& material);
    Material& GetMaterial() { return m_material; }
    const Material& GetMaterial() const { return m_material; }

    // 变换（委托给节点）
    SceneNode& GetNode() { return m_node; }
    const SceneNode& GetNode() const { return m_node; }

    // 选择状态
    bool IsSelected() const { return m_selected; }
    void SetSelected(bool selected) { m_selected = selected; }

    // 渲染
    void Render();

private:
    SceneNode m_node;
    ObjectType m_type;
    
    std::shared_ptr<Mesh> m_mesh;
    std::shared_ptr<GaussianCloud> m_gaussianCloud;
    
    Material m_material;
    bool m_selected;
};

