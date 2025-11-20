#pragma once
#include <glm/glm.hpp>
#include "Mesh.h"

namespace myLib {

    class Pedestrian {
    public:
        Pedestrian(const glm::vec3& startPos, const glm::vec3& targetPos, float speed);

        void Update(float deltaTime);
        void RenderBillboard(Shader& shader, const glm::vec3& cameraPos);

        bool HasReachedTarget() const { return reachedTarget; }

    private:
        glm::vec3 position;
        glm::vec3 targetPos;
        glm::vec3 direction;
        float speed;
        bool reachedTarget;

        Mesh* billboardMesh;
        glm::vec3 color;
    };

}