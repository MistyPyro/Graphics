#include "CityGenerator.h"
#include "MeshGenerator.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <GLFW/glfw3.h>

namespace myLib {

    CityGenerator::CityGenerator(int citySize, int blockSize)
        : citySize(citySize), blockSize(blockSize), streetWidth(4.0f),
        exclusionCenter(0.0f, 0.0f, 0.0f), exclusionRadius(0.0f),
        minBuildingHeight(10.0f), maxBuildingHeight(50.0f), buildingYOffset(0.0f) {
        srand(static_cast<unsigned>(time(0)));

        //it creates the street mesh 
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

                //it skips if in exclusion zone
                if (IsInExclusionZone(posX, posZ)) {
                    continue;
                }

                //it creates the building
                Building building;

                //NEW: Apply the Y offset to lower buildings
                building.position = glm::vec3(posX, buildingYOffset, posZ);

                //NEW: Use configurable height range
                float heightRange = maxBuildingHeight - minBuildingHeight;
                float randomHeight = minBuildingHeight + (rand() % (int)heightRange);

                building.size = glm::vec3(
                    blockSize * 0.8f,
                    randomHeight,
                    blockSize * 0.8f
                );

                //it adds color variation
                int colorType = rand() % 5;
                switch (colorType) {
                case 0: building.color = glm::vec3(0.6f, 0.6f, 0.65f); break; //it is gray
                case 1: building.color = glm::vec3(0.7f, 0.65f, 0.6f); break; //it is beige
                case 2: building.color = glm::vec3(0.5f, 0.55f, 0.6f); break; //it is blue-gray
                case 3: building.color = glm::vec3(0.65f, 0.6f, 0.55f); break; //it is brown
                case 4: building.color = glm::vec3(0.55f, 0.6f, 0.65f); break; //it is steel blue
                }

                //it creates the mesh with appropriate window rows based on height
                int windowRows = static_cast<int>(building.size.y / 3.0f);
                int windowCols = 4;
                MeshData buildingData = createBuilding(building.size.x, building.size.y,
                    building.size.z, windowRows, windowCols);
                building.mesh = new Mesh(buildingData);

                buildings.push_back(building);
            }
        }

        std::cout << "Generated " << buildings.size() << " buildings in " << citySize
            << "x" << citySize << " grid" << std::endl;
        std::cout << "Building heights: " << minBuildingHeight << " to "
            << maxBuildingHeight << " units" << std::endl;
        std::cout << "Building Y offset: " << buildingYOffset << " units" << std::endl;
    }

    void CityGenerator::GenerateStreets() {
        streets.clear();

        //it creates a grid of streets
        float halfCity = (citySize * blockSize) / 2.0f;

        //they are the horizontal streets
        for (int i = 0; i <= citySize; i++) {
            float z = -halfCity + i * blockSize;
            Street street;
            street.start = glm::vec3(-halfCity, buildingYOffset, z);
            street.end = glm::vec3(halfCity, buildingYOffset, z);
            street.width = streetWidth;
            streets.push_back(street);
        }

        //they are the vertical streets
        for (int i = 0; i <= citySize; i++) {
            float x = -halfCity + i * blockSize;
            Street street;
            street.start = glm::vec3(x, buildingYOffset, -halfCity);
            street.end = glm::vec3(x, buildingYOffset, halfCity);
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

                //it skips if in exclusion zone
                if (IsInExclusionZone(posX, posZ)) {
                    continue;
                }

                //it gives random building dimensions
                float buildingWidth = (blockSize - streetWidth) * 0.8f;
                float buildingDepth = (blockSize - streetWidth) * 0.8f;

                //NEW: Use configurable height range
                float heightRange = maxBuildingHeight - minBuildingHeight;
                float buildingHeight = minBuildingHeight + (rand() % (int)heightRange);

                //it creates a random color for the buildings 
                glm::vec3 color;
                int colorType = rand() % 5;
                switch (colorType) {
                case 0: color = glm::vec3(0.6f, 0.6f, 0.65f); break; //it is gray
                case 1: color = glm::vec3(0.7f, 0.65f, 0.6f); break; //it is beige
                case 2: color = glm::vec3(0.5f, 0.55f, 0.6f); break; //it is blue-gray
                case 3: color = glm::vec3(0.65f, 0.6f, 0.55f); break; //it is brown
                case 4: color = glm::vec3(0.55f, 0.6f, 0.65f); break; //it is steel blue
                }

                Building building;
                //NEW: Apply the Y offset
                building.position = glm::vec3(posX, buildingYOffset, posZ);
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

        std::cout << "Generated " << buildings.size() << " buildings in " << citySize
            << "x" << citySize << " grid" << std::endl;
        std::cout << "Building heights: " << minBuildingHeight << " to "
            << maxBuildingHeight << " units" << std::endl;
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
            shader.setFloat("time", time);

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

            //it pushes out along minimum penetration axis
            glm::vec3 resolvedPos = position;
            const float pushoutMargin = 0.1f; //it is a small margin to prevent re-collision

            switch (direction) {
            case 0: resolvedPos.x = min.x - pushoutMargin; break; //it pushes left
            case 1: resolvedPos.x = max.x + pushoutMargin; break; //it pushes right
            case 2: resolvedPos.y = min.y - pushoutMargin; break; //it pushes down
            case 3: resolvedPos.y = max.y + pushoutMargin; break; //it pushes up
            case 4: resolvedPos.z = min.z - pushoutMargin; break; //it pushes back
            case 5: resolvedPos.z = max.z + pushoutMargin; break; //it pushes forward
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

            //it is the Ray-AABB intersection using the slab method
            float tMin = 0.0f;
            float tMax = maxDistance;

            //it checks each axis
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