#include "Pedestrian.h"
#include "MeshGenerator.h"
#include <cstdlib>

namespace myLib {

    Pedestrian::Pedestrian(const glm::vec3& startPos, const glm::vec3& targetPos, float speed)
        : position(startPos), targetPos(targetPos), speed(speed), reachedTarget(false) {

        direction = glm::normalize(targetPos - startPos);

        //it creates/picks a random pedestrian color for their clothing
        color = glm::vec3(
            (rand() % 100) / 100.0f,
            (rand() % 100) / 100.0f,
            (rand() % 100) / 100.0f
        );

        //it creates a simple plane for the billboard
        MeshData billboardData = createPlane(0.8f, 1.8f, 1);
        billboardMesh = new Mesh(billboardData);
    }

    void Pedestrian::Update(float deltaTime) {
        if (reachedTarget) return;

        position += direction * speed * deltaTime;

        if (glm::distance(position, targetPos) < 0.5f) {
            reachedTarget = true;
        }
    }

    void Pedestrian::RenderBillboard(Shader& shader, const glm::vec3& cameraPos) {
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, position);

        //it rotates the billboard to always face the camera
        glm::vec3 toCamera = glm::normalize(cameraPos - position);
        float angle = atan2(toCamera.x, toCamera.z);
        model = glm::rotate(model, angle, glm::vec3(0, 1, 0));

        //it rotates to stand upright
        model = glm::rotate(model, glm::radians(90.0f), glm::vec3(1, 0, 0));

        shader.setMat4("model", model);
        shader.setVec3ID("buildingColor", color);
        shader.setInt("windowRows", 0);

        billboardMesh->draw(false);
    }

}