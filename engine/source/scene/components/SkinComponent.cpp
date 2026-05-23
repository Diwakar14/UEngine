#include "scene/components/SkinComponent.h"
#include "scene/GameObject.h"

namespace eng
{
    void SkinComponent::SetSkin(const std::vector<GameObject *> &joints, const std::vector<glm::mat4> &inverseBind)
    {
        m_joints = joints;
        m_inverseBind = inverseBind;
        m_jointMatrices.resize(m_joints.size(), glm::mat4(1.0f));
    }

    void SkinComponent::RecomputeMatrices()
    {
        if (m_joints.empty())
        {
            m_jointMatrices.clear();
            return;
        }

        if (m_jointMatrices.size() != m_joints.size())
        {
            m_jointMatrices.resize(m_joints.size(), glm::mat4(1.0f));
        }

        for (size_t i = 0; i < m_joints.size(); ++i)
        {
            GameObject *j = m_joints[i];
            if (!j)
            {
                m_jointMatrices[i] = glm::mat4(1.0f);
                continue;
            }

            // Compute world-space bone matrix: jointWorld * inverseBind
            glm::mat4 jointWorld = j->GetWorldTransform();
            glm::mat4 invBind = (i < m_inverseBind.size()) ? m_inverseBind[i] : glm::mat4(1.0f);
            m_jointMatrices[i] = jointWorld * invBind;
        }
    }

    const std::vector<glm::mat4> &SkinComponent::GetJointMatrices()
    {
        // Always recompute so caller gets fresh matrices
        RecomputeMatrices();
        return m_jointMatrices;
    }

    void SkinComponent::Update(float deltaTime)
    {
        // Keep Update to recompute as well (some users may rely on Update order)
        RecomputeMatrices();
    }
}