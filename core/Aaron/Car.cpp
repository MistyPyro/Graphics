#include "Car.h"
#include "MeshGenerator.h"
#include <cstdlib>

namespace myLib {

    Car::Car(const glm::vec3& startPos, const glm::vec3& targetPos, float speed)
        : position(startPos), targetPos(targetPos), speed(speed), reachedTarget(false) {

        direction = glm::normalize(targetPos - startPos);

        //it creates a random car color
        int colorType = rand() % 5;
        switch (colorType) {
        case 0: color = glm::vec3(0.8f, 0.1f, 0.1f); break; //it is red
        case 1: color = glm::vec3(0.1f, 0.1f, 0.8f); break; //it is blue
        case 2: color = glm::vec3(0.1f, 0.8f, 0.1f); break; //it is green
        case 3: color = glm::vec3(0.9f, 0.9f, 0.1f); break; //it is yellow
        case 4: color = glm::vec3(0.2f, 0.2f, 0.2f); break; //it is black
        }

        //it creates a simple car mesh (box)
        MeshData carData = createBuilding(2.0f, 1.0f, 1.0f, 0, 0);
        mesh = new Mesh(carData);
    }

    void Car::Update(float deltaTime) {
        if (reachedTarget) return;

        position += direction * speed * deltaTime;

        //it checks if it reached its target
        if (glm::distance(position, targetPos) < 1.0f) {
            reachedTarget = true;
        }
    }

    void Car::Render(Shader& shader) {
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, position);

        //it rotates to face direction
        float angle = atan2(direction.z, direction.x);
        model = glm::rotate(model, angle - glm::radians(90.0f), glm::vec3(0, 1, 0));

        shader.setMat4("model", model);
        shader.setVec3ID("buildingColor", color);
        shader.setInt("windowRows", 0);

        mesh->draw(false);
    }

}