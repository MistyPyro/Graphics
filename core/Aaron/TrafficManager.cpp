#include "TrafficManager.h"
#include "CityGenerator.h"  
#include "Model.h"      
#include "Shader.h"       
#include <iostream>
#include <cstdlib>
#include <glm/gtc/matrix_transform.hpp>

namespace myLib {

    TrafficManager::TrafficManager(CityGenerator* cityGen)
        : city(cityGen), trafficVisible(true), currentlyVisible(true), dissolveSpeed(1.5f) {
        LoadModels();

        //it spawns some vehicles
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
            v.dissolveAmount = 0.0f; //it starts fully visible
            v.isDissolving = false;

            if (!vehicleModels.empty()) {
                v.model = vehicleModels[rand() % vehicleModels.size()];
            }
            else {
                v.model = nullptr;
            }

            v.scale = glm::vec3(0.5f, 0.5f, 0.5f);
            vehicles.push_back(v);
        }

        //it spawns some pedestrians
        for (int i = 0; i < 20; i++) {
            Pedestrian p;
            p.position = glm::vec3(
                (rand() % 100 - 50),
                -1.0f,
                (rand() % 100 - 50)
            );
            p.velocity = glm::vec3(0.2f, 0.0f, 0.0f);
            p.rotation = 0.0f;
            p.dissolveAmount = 0.0f; //it starts fully visible
            p.isDissolving = false;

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
            vehicleModels.push_back(new Model("assets/models/JeffTextured.fbx"));
            vehicleModels.push_back(new Model("assets/models/BlackSpiderMan.fbx"));
            vehicleModels.push_back(new Model("assets/models/MOONN.fbx"));
            vehicleModels.push_back(new Model("assets/models/Robot.fbx"));
            vehicleModels.push_back(new Model("assets/models/IronSpidermans.fbx"));
            vehicleModels.push_back(new Model("assets/models/ManSpider.fbx"));
            vehicleModels.push_back(new Model("assets/models/SpiderBot.fbx"));
            vehicleModels.push_back(new Model("assets/models/ScaryJeffy.fbx"));
            std::cout << "Loaded " << vehicleModels.size() << " vehicle models" << std::endl;
        }
        catch (const std::exception& e) {
            std::cerr << "Failed to load vehicle models: " << e.what() << std::endl;
        }

        try {
            pedestrianModels.push_back(new Model("assets/models/spidermanTexturedTest.fbx"));
            pedestrianModels.push_back(new Model("assets/models/JeffTextured.fbx"));
            pedestrianModels.push_back(new Model("assets/models/Robot.fbx"));
            pedestrianModels.push_back(new Model("assets/models/MOONN.fbx"));
            pedestrianModels.push_back(new Model("assets/models/BlackSpiderMan.fbx"));
            pedestrianModels.push_back(new Model("assets/models/IronSpidermans.fbx"));
            pedestrianModels.push_back(new Model("assets/models/ManSpider.fbx"));
            pedestrianModels.push_back(new Model("assets/models/SpiderBot.fbx"));
            pedestrianModels.push_back(new Model("assets/models/ScaryJeffy.fbx"));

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

    void TrafficManager::SetTrafficVisible(bool visible) {
        trafficVisible = visible;

        //it starts the dissolve animation for all vehicles and pedestrians
        for (auto& v : vehicles) {
            v.isDissolving = true;
        }
        for (auto& p : pedestrians) {
            p.isDissolving = true;
        }
    }

    bool TrafficManager::IsDissolveComplete() const {
        //it checks if we're fading out and all entities are fully dissolved
        if (!trafficVisible) {
            for (const auto& v : vehicles) {
                if (v.dissolveAmount < 1.0f) return false;
            }
            for (const auto& p : pedestrians) {
                if (p.dissolveAmount < 1.0f) return false;
            }
            return true;
        }
        //it checks if we're fading in and all entities are fully visible
        else {
            for (const auto& v : vehicles) {
                if (v.dissolveAmount > 0.0f) return false;
            }
            for (const auto& p : pedestrians) {
                if (p.dissolveAmount > 0.0f) return false;
            }
            return true;
        }
    }

    void TrafficManager::Update(float deltaTime) {
        //it updates dissolve amounts for vehicles
        for (auto& v : vehicles) {
            if (v.isDissolving) {
                if (trafficVisible) {
                    //it fades in (dissolve from 1.0 to 0.0)
                    v.dissolveAmount -= dissolveSpeed * deltaTime;
                    if (v.dissolveAmount <= 0.0f) {
                        v.dissolveAmount = 0.0f;
                        v.isDissolving = false;
                    }
                }
                else {
                    //it fades out (dissolve from 0.0 to 1.0)
                    v.dissolveAmount += dissolveSpeed * deltaTime;
                    if (v.dissolveAmount >= 1.0f) {
                        v.dissolveAmount = 1.0f;
                        v.isDissolving = false;
                    }
                }
            }
        }

        //it updates dissolve amounts for pedestrians
        for (auto& p : pedestrians) {
            if (p.isDissolving) {
                if (trafficVisible) {
                    //it fades in (dissolve from 1.0 to 0.0)
                    p.dissolveAmount -= dissolveSpeed * deltaTime;
                    if (p.dissolveAmount <= 0.0f) {
                        p.dissolveAmount = 0.0f;
                        p.isDissolving = false;
                    }
                }
                else {
                    //it fades out (dissolve from 0.0 to 1.0)
                    p.dissolveAmount += dissolveSpeed * deltaTime;
                    if (p.dissolveAmount >= 1.0f) {
                        p.dissolveAmount = 1.0f;
                        p.isDissolving = false;
                    }
                }
            }
        }

        //it only updates positions if traffic is visible or still fading out
        if (trafficVisible || !IsDissolveComplete()) {
            //it updates vehicles
            for (auto& v : vehicles) {
                v.position += v.velocity * deltaTime;

                if (v.position.x > 100.0f) v.position.x = -100.0f;
                if (v.position.x < -100.0f) v.position.x = 100.0f;
                if (v.position.z > 100.0f) v.position.z = -100.0f;
                if (v.position.z < -100.0f) v.position.z = 100.0f;

                v.rotation = atan2(v.velocity.z, v.velocity.x);
            }

            //it updates pedestrians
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
    }

    void TrafficManager::Render(Shader& shader) {
        //it only renders if visible or dissolving
        if (!trafficVisible && IsDissolveComplete()) {
            return; //it skips rendering if fully dissolved
        }

        //it renders vehicles
        for (const auto& v : vehicles) {
            if (v.model) {
                glm::mat4 transform = glm::mat4(1.0f);
                transform = glm::translate(transform, v.position);
                transform = glm::rotate(transform, v.rotation, glm::vec3(0.0f, 1.0f, 0.0f));

                //it rotates the model to stand upright (same as main Spider-Man)
                transform = glm::rotate(transform, glm::radians(90.0f), glm::vec3(-1.0f, 0.0f, 0.0f));

                transform = glm::scale(transform, v.scale);

                shader.setMat4("model", transform);
                v.model->Draw(shader);
            }
        }

        //it renders pedestrians
        for (const auto& p : pedestrians) {
            if (p.model) {
                glm::mat4 transform = glm::mat4(1.0f);
                transform = glm::translate(transform, p.position);
                transform = glm::rotate(transform, p.rotation, glm::vec3(0.0f, 1.0f, 0.0f));

                //it rotates the model to stand upright (same as main Spider-Man)
                transform = glm::rotate(transform, glm::radians(90.0f), glm::vec3(-1.0f, 0.0f, 0.0f));

                transform = glm::scale(transform, p.scale);

                shader.setMat4("model", transform);
                p.model->Draw(shader);
            }
        }
    }

    void TrafficManager::RenderWithDissolve(Shader& normalShader, Shader& dissolveShader) {
        //it only renders if visible or dissolving
        if (!trafficVisible && IsDissolveComplete()) {
            return; //it skips rendering if fully dissolved
        }

        //it renders vehicles
        for (const auto& v : vehicles) {
            if (v.model) {
                glm::mat4 transform = glm::mat4(1.0f);
                transform = glm::translate(transform, v.position);
                transform = glm::rotate(transform, v.rotation, glm::vec3(0.0f, 1.0f, 0.0f));

                //it rotates the model to stand upright (same as main Spider-Man)
                transform = glm::rotate(transform, glm::radians(90.0f), glm::vec3(-1.0f, 0.0f, 0.0f));

                transform = glm::scale(transform, v.scale);

                //it chooses shader based on dissolve state
                if (v.dissolveAmount > 0.0f) {
                    //it uses dissolve shader
                    dissolveShader.use();
                    dissolveShader.setMat4("model", transform);
                    dissolveShader.setFloat("dissolveAmount", v.dissolveAmount);
                    dissolveShader.setFloat("edgeWidth", 0.1f);
                    dissolveShader.setVec3ID("edgeColor", glm::vec3(1.0f, 0.5f, 0.0f));
                    dissolveShader.setFloat("noiseScale", 3.0f);
                    v.model->Draw(dissolveShader);
                }
                else {
                    //it uses normal shader
                    normalShader.use();
                    normalShader.setMat4("model", transform);
                    v.model->Draw(normalShader);
                }
            }
        }

        //it renders pedestrians
        for (const auto& p : pedestrians) {
            if (p.model) {
                glm::mat4 transform = glm::mat4(1.0f);
                transform = glm::translate(transform, p.position);
                transform = glm::rotate(transform, p.rotation, glm::vec3(0.0f, 1.0f, 0.0f));

                //it rotates the model to stand upright (same as main Spider-Man)
                transform = glm::rotate(transform, glm::radians(90.0f), glm::vec3(-1.0f, 0.0f, 0.0f));

                transform = glm::scale(transform, p.scale);

                //it chooses shader based on dissolve state
                if (p.dissolveAmount > 0.0f) {
                    //it uses dissolve shader
                    dissolveShader.use();
                    dissolveShader.setMat4("model", transform);
                    dissolveShader.setFloat("dissolveAmount", p.dissolveAmount);
                    dissolveShader.setFloat("edgeWidth", 0.1f);
                    dissolveShader.setVec3ID("edgeColor", glm::vec3(1.0f, 0.5f, 0.0f));
                    dissolveShader.setFloat("noiseScale", 3.0f);
                    p.model->Draw(dissolveShader);
                }
                else {
                    //it uses normal shader
                    normalShader.use();
                    normalShader.setMat4("model", transform);
                    p.model->Draw(normalShader);
                }
            }
        }
    }

} // namespace myLib