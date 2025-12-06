#pragma once
#include <vector>
#include <glm/glm.hpp>
#include "Mesh.h"

namespace myLib {

    struct Building {
        glm::vec3 position;
        glm::vec3 size;
        glm::vec3 color;
        Mesh* mesh;

        //it is the collision bounds
        glm::vec3 GetMin() const {
            return glm::vec3(
                position.x - size.x / 2.0f,
                position.y,
                position.z - size.z / 2.0f
            );
        }

        glm::vec3 GetMax() const {
            return glm::vec3(
                position.x + size.x / 2.0f,
                position.y + size.y,
                position.z + size.z / 2.0f
            );
        }

        //it checks if point is inside building
        bool ContainsPoint(const glm::vec3& point) const {
            glm::vec3 min = GetMin();
            glm::vec3 max = GetMax();

            return point.x >= min.x && point.x <= max.x &&
                point.y >= min.y && point.y <= max.y &&
                point.z >= min.z && point.z <= max.z;
        }
    };

    struct Street {
        glm::vec3 start;
        glm::vec3 end;
        float width;
    };

    class CityGenerator {
    public:
        CityGenerator(int citySize, int blockSize);
        ~CityGenerator();

        void Generate();
        void Render(Shader& shader, const glm::mat4& view, const glm::mat4& projection, float time);

        std::vector<Building>& GetBuildings() { return buildings; }
        std::vector<Street>& GetStreets() { return streets; }

        //Collision detection methods
        bool CheckCollision(const glm::vec3& point, Building** collidedBuilding = nullptr);
        bool RaycastToBuilding(const glm::vec3& origin, const glm::vec3& direction,
            float maxDistance, glm::vec3& hitPoint, Building** hitBuilding = nullptr);
        glm::vec3 ResolveCollision(const glm::vec3& position, const glm::vec3& previousPosition);

        void SetExclusionZone(glm::vec3 center, float radius) {
            exclusionCenter = center;
            exclusionRadius = radius;
        }

        bool IsInExclusionZone(float x, float z) {
            float dx = x - exclusionCenter.x;
            float dz = z - exclusionCenter.z;
            float distSq = dx * dx + dz * dz;
            return distSq < (exclusionRadius * exclusionRadius);
        }

    private:
        void GenerateGrid();
        void GenerateBuildings();
        void GenerateStreets();

        glm::vec3 exclusionCenter;// Center of area to keep clear
        float exclusionRadius;// Radius of clear area

        int citySize;
        int blockSize;
        float streetWidth;

        std::vector<Building> buildings;
        std::vector<Street> streets;
        Mesh* streetMesh;
    };

}