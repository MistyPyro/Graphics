#include "TrafficManager.h"
#include "CityGenerator.h"  
#include "Model.h"      
#include "Shader.h"       
#include <iostream>
#include <cstdlib>
#include <glm/gtc/matrix_transform.hpp>

namespace myLib {

    TrafficManager::TrafficManager(CityGenerator* cityGen) : city(cityGen) {
        LoadModels();  // Load models first

        // Spawn some vehicles
        for (int i = 0; i < 10; i++) {
            Vehicle v;
            v.position = glm::vec3(
                (rand() % 100 - 50),
                -0.3f,
                (rand() % 100 - 50)
            );
            v.velocity = glm::vec3(0.5f, 0.0f, 0.0f);
            v.rotation = 0.0f;
            v.pathIndex = 0;
          
            if (!vehicleModels.empty()) {
                v.model = vehicleModels[rand() % vehicleModels.size()];
            }
            else {
                v.model = nullptr;
            }

            v.scale = glm::vec3(0.5f, 0.5f, 0.5f);
            vehicles.push_back(v);
        }

        // Spawn some pedestrians
        for (int i = 0; i < 20; i++) {
            Pedestrian p;
            p.position = glm::vec3(
                (rand() % 100 - 50),
                -1.0f,
                (rand() % 100 - 50)
            );
            p.velocity = glm::vec3(0.2f, 0.0f, 0.0f);
            p.rotation = 0.0f;

            if (!pedestrianModels.empty()) {
                p.model = pedestrianModels[rand() % pedestrianModels.size()];
            }
            else {
                p.model = nullptr;
            }

            p.scale = glm::vec3(1.0f, 1.0f, 1.0f);
            pedestrians.push_back(p);
        }

        std::cout << "Spawned " << vehicles.size() << " vehicles and "
            << pedestrians.size() << " pedestrians" << std::endl;
    }

    void TrafficManager::LoadModels() {
        try {
            vehicleModels.push_back(new Model("assets/models/spidermanTexturedTest.fbx"));
            // vehicleModels.push_back(new Model("assets/models/car2.fbx"));
            std::cout << "Loaded " << vehicleModels.size() << " vehicle models" << std::endl;
        }
        catch (const std::exception& e) {
            std::cerr << "Failed to load vehicle models: " << e.what() << std::endl;
        }

        try {
             pedestrianModels.push_back(new Model("assets/models/spidermanTexturedTest.fbx"));
            // pedestrianModels.push_back(new Model("assets/models/person2.fbx"));
            std::cout << "Loaded " << pedestrianModels.size() << " pedestrian models" << std::endl;
        }
        catch (const std::exception& e) {
            std::cerr << "Failed to load pedestrian models: " << e.what() << std::endl;
        }
    }

    TrafficManager::~TrafficManager() {
        for (auto* m : vehicleModels) {
            delete m;
        }
        for (auto* m : pedestrianModels) {
            delete m;
        }
    }

    void TrafficManager::Update(float deltaTime) {
        // Update vehicles
        for (auto& v : vehicles) {
            v.position += v.velocity * deltaTime;

            if (v.position.x > 100.0f) v.position.x = -100.0f;
            if (v.position.x < -100.0f) v.position.x = 100.0f;
            if (v.position.z > 100.0f) v.position.z = -100.0f;
            if (v.position.z < -100.0f) v.position.z = 100.0f;

            v.rotation = atan2(v.velocity.z, v.velocity.x);
        }

        // Update pedestrians
        for (auto& p : pedestrians) {
            p.position += p.velocity * deltaTime;

            if (rand() % 100 < 2) {
                float angle = (rand() % 360) * 3.14159f / 180.0f;
                p.velocity = glm::vec3(cos(angle), 0.0f, sin(angle)) * 0.2f;
            }

            if (p.position.x > 100.0f) p.position.x = -100.0f;
            if (p.position.x < -100.0f) p.position.x = 100.0f;
            if (p.position.z > 100.0f) p.position.z = -100.0f;
            if (p.position.z < -100.0f) p.position.z = 100.0f;

            p.rotation = atan2(p.velocity.z, p.velocity.x);
        }
    }

    void TrafficManager::Render(::Shader& shader) { 
        // Render vehicles
        for (const auto& v : vehicles) {
            if (v.model) {
                glm::mat4 transform = glm::mat4(1.0f);
                transform = glm::translate(transform, v.position);
                transform = glm::rotate(transform, v.rotation, glm::vec3(0.0f, 1.0f, 0.0f));
                transform = glm::scale(transform, v.scale);

                shader.setMat4("model", transform);
                v.model->Draw(shader);
            }
        }

        // Render pedestrians
        for (const auto& p : pedestrians) {
            if (p.model) {
                glm::mat4 transform = glm::mat4(1.0f); 
                transform = glm::translate(transform, p.position);
                transform = glm::rotate(transform, p.rotation, glm::vec3(0.0f, 1.0f, 0.0f));
                transform = glm::scale(transform, p.scale);

                shader.setMat4("model", transform);
                p.model->Draw(shader);
            }
        }
    }

} // namespace myLib