#include "CityGenerator.h"
#include "MeshGenerator.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <GLFW/glfw3.h>

namespace myLib {

    CityGenerator::CityGenerator(int citySize, int blockSize)
        : citySize(citySize), blockSize(blockSize), streetWidth(4.0f), exclusionCenter(0.0f, 0.0f, 0.0f), exclusionRadius(0.0f) {
        srand(static_cast<unsigned>(time(0)));

        // Create street mesh 
        MeshData streetData = createPlane(streetWidth, blockSize, 1);
        streetMesh = new Mesh(streetData);
    }

    CityGenerator::~CityGenerator() {
        for (auto& building : buildings) {
            delete building.mesh;
        }
        delete streetMesh;
    }

    void CityGenerator::Generate() {
        buildings.clear();

        int gridSize = citySize;
        float blockSpacing = blockSize * 1.5f;

        float startX = -(gridSize * blockSpacing) / 2.0f;
        float startZ = -(gridSize * blockSpacing) / 2.0f;

        for (int x = 0; x < gridSize; x++) {
            for (int z = 0; z < gridSize; z++) {
                float posX = startX + x * blockSpacing;
                float posZ = startZ + z * blockSpacing;

                // Skip if in exclusion zone
                if (IsInExclusionZone(posX, posZ)) {
                    continue;
                }

                // Create building
                Building building;
                building.position = glm::vec3(posX, 0.0f, posZ);
                building.size = glm::vec3(
                    blockSize * 0.8f,
                    5.0f + (rand() % 10),
                    blockSize * 0.8f
                );

                // Add color (you might need this)
                building.color = glm::vec3(0.6f, 0.6f, 0.65f);

                // Create mesh (you might need this)
                int windowRows = 5;
                int windowCols = 4;
                MeshData buildingData = createBuilding(building.size.x, building.size.y,
                    building.size.z, windowRows, windowCols);
                building.mesh = new Mesh(buildingData);

                buildings.push_back(building);
            }
        }

        std::cout << "Generated " << buildings.size() << " buildings" << std::endl;
    }

    void CityGenerator::GenerateStreets() {
        streets.clear();

        // Create grid of streets
        float halfCity = (citySize * blockSize) / 2.0f;

        // Horizontal streets
        for (int i = 0; i <= citySize; i++) {
            float z = -halfCity + i * blockSize;
            Street street;
            street.start = glm::vec3(-halfCity, 0, z);
            street.end = glm::vec3(halfCity, 0, z);
            street.width = streetWidth;
            streets.push_back(street);
        }

        // Vertical streets
        for (int i = 0; i <= citySize; i++) {
            float x = -halfCity + i * blockSize;
            Street street;
            street.start = glm::vec3(x, 0, -halfCity);
            street.end = glm::vec3(x, 0, halfCity);
            street.width = streetWidth;
            streets.push_back(street);
        }
    }

    void CityGenerator::GenerateBuildings() {
        buildings.clear();

        float halfCity = (citySize * blockSize) / 2.0f;

        //it places buildings in each block
        for (int x = 0; x < citySize; x++) {
            for (int z = 0; z < citySize; z++) {
                //it skips some blocks randomly 
                if (rand() % 100 < 20) continue;

                //it calculates the block center
                float posX = -halfCity + x * blockSize + blockSize / 2.0f;
                float posZ = -halfCity + z * blockSize + blockSize / 2.0f;

                //it gives random building dimensions
                float buildingWidth = (blockSize - streetWidth) * 0.8f;
                float buildingDepth = (blockSize - streetWidth) * 0.8f;
                float buildingHeight = 5.0f + (rand() % 20); // 5 to 25 units tall

                // Random color for the buildings 
                glm::vec3 color;
                int colorType = rand() % 4;
                switch (colorType) {
                case 0: color = glm::vec3(0.6f, 0.6f, 0.65f); break; // Gray
                case 1: color = glm::vec3(0.7f, 0.65f, 0.6f); break; // Beige
                case 2: color = glm::vec3(0.5f, 0.55f, 0.6f); break; // Blue-gray
                case 3: color = glm::vec3(0.65f, 0.6f, 0.55f); break; // Brown
                }

                Building building;
                building.position = glm::vec3(posX, 0, posZ);
                building.size = glm::vec3(buildingWidth, buildingHeight, buildingDepth);
                building.color = color;

                //it creates the building mesh
                int windowRows = static_cast<int>(buildingHeight / 3.0f);
                int windowCols = 4;
                MeshData buildingData = createBuilding(buildingWidth, buildingHeight,
                    buildingDepth, windowRows, windowCols);
                building.mesh = new Mesh(buildingData);

                buildings.push_back(building);
            }
        }

        std::cout << "Generated " << buildings.size() << " buildings" << std::endl;
    }

    void CityGenerator::Render(Shader& shader, const glm::mat4& view, const glm::mat4& projection, float time) {
                                                                                          
        shader.use();
        shader.setMat4("view", view);
        shader.setMat4("projection", projection);
        shader.setVec3ID("lightPos", glm::vec3(10, 50, 10));
        shader.setFloat("time", time);

        //it renders the buildings
        for (const auto& building : buildings) {
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, building.position);
            shader.setMat4("model", model);
            shader.setVec3ID("buildingColor", building.color);
            shader.setInt("windowRows", 10);
            shader.setInt("windowCols", 4);

            building.mesh->draw(false);
        }

        //it renders the streets as simple dark planes
        shader.setVec3ID("buildingColor", glm::vec3(0.2f, 0.2f, 0.2f));
        shader.setInt("windowRows", 0);

        for (const auto& street : streets) {
            glm::mat4 model = glm::mat4(1.0f);
            glm::vec3 center = (street.start + street.end) * 0.5f;
            model = glm::translate(model, center);

            if (abs(street.start.x - street.end.x) < 0.1f) {
                model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0, 1, 0));
            }

            shader.setMat4("model", model);
            streetMesh->draw(false);
        }
    }

    bool CityGenerator::CheckCollision(const glm::vec3& point, Building** collidedBuilding) {
        for (auto& building : buildings) {
            if (building.ContainsPoint(point)) {
                if (collidedBuilding) {
                    *collidedBuilding = &building;
                }
                return true;
            }
        }
        return false;
    }

    glm::vec3 CityGenerator::ResolveCollision(const glm::vec3& position, const glm::vec3& previousPosition) {
        Building* hitBuilding = nullptr;

        //it checks if current position is inside a building
        if (CheckCollision(position, &hitBuilding)) {
            glm::vec3 min = hitBuilding->GetMin();
            glm::vec3 max = hitBuilding->GetMax();

            //it calculates penetration depth on each axis
            float penetrationLeft = position.x - min.x;
            float penetrationRight = max.x - position.x;
            float penetrationBottom = position.y - min.y;
            float penetrationTop = max.y - position.y;
            float penetrationBack = position.z - min.z;
            float penetrationFront = max.z - position.z;

            //it finds the minimum penetration or the closest surface
            float minPenetration = penetrationLeft;
            int direction = 0;

            if (penetrationRight < minPenetration) { minPenetration = penetrationRight; direction = 1; }
            if (penetrationBottom < minPenetration) { minPenetration = penetrationBottom; direction = 2; }
            if (penetrationTop < minPenetration) { minPenetration = penetrationTop; direction = 3; }
            if (penetrationBack < minPenetration) { minPenetration = penetrationBack; direction = 4; }
            if (penetrationFront < minPenetration) { minPenetration = penetrationFront; direction = 5; }

            //it pushs out along minimum penetration axis
            glm::vec3 resolvedPos = position;
            const float pushoutMargin = 0.1f; //it is the small margin to prevent re-collision

            switch (direction) {
            case 0: resolvedPos.x = min.x - pushoutMargin; break; // Push left
            case 1: resolvedPos.x = max.x + pushoutMargin; break; // Push right
            case 2: resolvedPos.y = min.y - pushoutMargin; break; // Push down
            case 3: resolvedPos.y = max.y + pushoutMargin; break; // Push up
            case 4: resolvedPos.z = min.z - pushoutMargin; break; // Push back
            case 5: resolvedPos.z = max.z + pushoutMargin; break; // Push forward
            }

            return resolvedPos;
        }

        return position; 
    }

    bool CityGenerator::RaycastToBuilding(const glm::vec3& origin, const glm::vec3& direction,
        float maxDistance, glm::vec3& hitPoint, Building** hitBuilding) {
        float closestDistance = maxDistance;
        bool hit = false;

        for (auto& building : buildings) {
            glm::vec3 min = building.GetMin();
            glm::vec3 max = building.GetMax();

            //it is the Ray-AABB intersection the slab method
            float tMin = 0.0f;
            float tMax = maxDistance;

            //it check each axis
            for (int i = 0; i < 3; i++) {
                float invD = 1.0f / direction[i];
                float t0 = (min[i] - origin[i]) * invD;
                float t1 = (max[i] - origin[i]) * invD;

                if (invD < 0.0f) std::swap(t0, t1);

                tMin = std::max(tMin, t0);
                tMax = std::min(tMax, t1);

                if (tMax < tMin) break;
            }

            //it checks if it has a valid intersection closer than previous
            if (tMin < tMax && tMin < closestDistance && tMin >= 0.0f) {
                closestDistance = tMin;
                hitPoint = origin + direction * tMin;
                if (hitBuilding) {
                    *hitBuilding = &building;
                }
                hit = true;
            }
        }

        return hit;
    }



}