#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>
#include <memory>
#include <string>
#include <algorithm>

class SceneNode {
public:
    SceneNode(const std::string& name = "Node");
    ~SceneNode();

    // 变换
    void SetPosition(const glm::vec3& position);
    void SetRotation(const glm::quat& rotation);
    void SetScale(const glm::vec3& scale);
    glm::vec3 GetPosition() const { return m_position; }
    glm::quat GetRotation() const { return m_rotation; }
    glm::vec3 GetScale() const { return m_scale; }

    // 变换矩阵
    glm::mat4 GetLocalTransform() const;
    glm::mat4 GetWorldTransform() const;
    void SetWorldTransform(const glm::mat4& transform);

    // 层次结构
    void AddChild(std::shared_ptr<SceneNode> child);
    void RemoveChild(std::shared_ptr<SceneNode> child);
    SceneNode* GetParent() const { return m_parent; }
    const std::vector<std::shared_ptr<SceneNode>>& GetChildren() const { return m_children; }

    // 名称
    std::string GetName() const { return m_name; }
    void SetName(const std::string& name) { m_name = name; }

    // 更新（计算世界变换）
    void Update();

private:
    std::string m_name;
    glm::vec3 m_position;
    glm::quat m_rotation;
    glm::vec3 m_scale;
    
    SceneNode* m_parent;
    std::vector<std::shared_ptr<SceneNode>> m_children;
    
    glm::mat4 m_worldTransform;
    bool m_dirty;
};

