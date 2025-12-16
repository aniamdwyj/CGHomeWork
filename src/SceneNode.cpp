#include "SceneNode.h"
#include <algorithm>

SceneNode::SceneNode(const std::string& name)
    : m_name(name)
    , m_position(0.0f)
    , m_rotation(1.0f, 0.0f, 0.0f, 0.0f)
    , m_scale(1.0f)
    , m_parent(nullptr)
    , m_dirty(true)
{
}

SceneNode::~SceneNode() {
    m_children.clear();
}

void SceneNode::SetPosition(const glm::vec3& position) {
    m_position = position;
    m_dirty = true;
}

void SceneNode::SetRotation(const glm::quat& rotation) {
    m_rotation = rotation;
    m_dirty = true;
}

void SceneNode::SetScale(const glm::vec3& scale) {
    m_scale = scale;
    m_dirty = true;
}

glm::mat4 SceneNode::GetLocalTransform() const {
    glm::mat4 T = glm::translate(glm::mat4(1.0f), m_position);
    glm::mat4 R = glm::mat4_cast(m_rotation);
    glm::mat4 S = glm::scale(glm::mat4(1.0f), m_scale);
    return T * R * S;
}

glm::mat4 SceneNode::GetWorldTransform() const {
    if (m_dirty) {
        const_cast<SceneNode*>(this)->Update();
    }
    return m_worldTransform;
}

void SceneNode::SetWorldTransform(const glm::mat4& transform) {
    m_worldTransform = transform;
    m_dirty = false;
}

void SceneNode::AddChild(std::shared_ptr<SceneNode> child) {
    if (child && child->m_parent != this) {
        if (child->m_parent) {
            child->m_parent->RemoveChild(child);
        }
        child->m_parent = this;
        m_children.push_back(child);
    }
}

void SceneNode::RemoveChild(std::shared_ptr<SceneNode> child) {
    auto it = std::find(m_children.begin(), m_children.end(), child);
    if (it != m_children.end()) {
        (*it)->m_parent = nullptr;
        m_children.erase(it);
    }
}

void SceneNode::Update() {
    if (m_parent) {
        m_worldTransform = m_parent->GetWorldTransform() * GetLocalTransform();
    } else {
        m_worldTransform = GetLocalTransform();
    }
    m_dirty = false;

    // 更新子节点
    for (auto& child : m_children) {
        child->Update();
    }
}

