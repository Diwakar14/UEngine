#pragma once
#include "scene/Component.h"
#include <vector>
#include <glm/mat4x4.hpp>

namespace eng
{
    class GameObject;

    class SkinComponent : public Component
    {
        COMPONENT(SkinComponent);

    public:
        void Update(float deltaTime) override;

        void SetSkin(const std::vector<GameObject *> &joints, const std::vector<glm::mat4> &inverseBind);
        const std::vector<glm::mat4> &GetJointMatrices();

    private:
        void RecomputeMatrices();

        std::vector<GameObject *> m_joints;
        std::vector<glm::mat4> m_inverseBind;
        std::vector<glm::mat4> m_jointMatrices;
    };
}