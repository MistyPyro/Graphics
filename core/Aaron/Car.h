#pragma once
#include <glm/glm.hpp>
#include "Mesh.h"

namespace myLib {

    class Car {
    public:
        Car(const glm::vec3& startPos, const glm::vec3& targetPos, float speed);

        void Update(float deltaTime);
        void Render(Shader& shader);

        bool HasReachedTarget() const { return reachedTarget; }
        glm::vec3 GetPosition() const { return position; }

    private:
        glm::vec3 position;
        glm::vec3 targetPos;
        glm::vec3 direction;
        float speed;
        bool reachedTarget;
        glm::vec3 color;

        Mesh* mesh;
    };

}