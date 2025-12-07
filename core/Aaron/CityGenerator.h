#pragma once
#include <vector>
#include <glm/glm.hpp>
#include "Mesh.h"
#include "Shader.h"

namespace myLib {

    //it is the structure for a building in the city
    struct Building {
        glm::vec3 position;  //it is the world position (center bottom)
        glm::vec3 size;      //it is width, height, depth
        glm::vec3 color;     //it is the building color
        Mesh* mesh;

        //it checks if a point is inside this building's bounding box
        bool ContainsPoint(const glm::vec3& point) const {
            glm::vec3 min = GetMin();
            glm::vec3 max = GetMax();

            return (point.x >= min.x && point.x <= max.x &&
                point.y >= min.y && point.y <= max.y &&
                point.z >= min.z && point.z <= max.z);
        }

        //it gets the minimum corner of the bounding box
        glm::vec3 GetMin() const {
            return position - glm::vec3(size.x / 2.0f, 0, size.z / 2.0f);
        }

        //it gets the maximum corner of the bounding box
        glm::vec3 GetMax() const {
            return position + glm::vec3(size.x / 2.0f, size.y, size.z / 2.0f);
        }
    };

    //it is the structure for a street
    struct Street {
        glm::vec3 start;
        glm::vec3 end;
        float width;
    };

    //it is the city generator class
    class CityGenerator {
    public:
        CityGenerator(int citySize = 5, int blockSize = 20);
        ~CityGenerator();

        //it generates the entire city (buildings + streets)
        void Generate();

        //it generates just the streets
        void GenerateStreets();

        //it generates just the buildings
        void GenerateBuildings();

        //it renders all buildings and streets
        void Render(Shader& shader, const glm::mat4& view, const glm::mat4& projection, float time);

        //it checks if a point collides with any building
        bool CheckCollision(const glm::vec3& point, Building** collidedBuilding = nullptr);

        //it resolves collision by pushing the object out of the building
        glm::vec3 ResolveCollision(const glm::vec3& position, const glm::vec3& previousPosition);

        //it shoots a ray and finds the first building hit
        bool RaycastToBuilding(const glm::vec3& origin, const glm::vec3& direction,
            float maxDistance, glm::vec3& hitPoint, Building** hitBuilding = nullptr);

        //it gets all buildings in the city
        const std::vector<Building>& GetBuildings() const { return buildings; }

        //it sets an exclusion zone where no buildings will spawn
        void SetExclusionZone(const glm::vec3& center, float radius) {
            exclusionCenter = center;
            exclusionRadius = radius;
        }

        //NEW: it sets the minimum and maximum building heights
        void SetBuildingHeightRange(float minHeight, float maxHeight) {
            minBuildingHeight = minHeight;
            maxBuildingHeight = maxHeight;
        }

        //NEW: it sets the city size (grid dimensions)
        void SetCitySize(int newCitySize) {
            citySize = newCitySize;
        }

        //NEW: it gets the current city size
        int GetCitySize() const {
            return citySize;
        }

        //NEW: it sets the vertical offset for buildings (how far down they start)
        void SetBuildingYOffset(float offset) {
            buildingYOffset = offset;
        }

        //NEW: it gets the current building Y offset
        float GetBuildingYOffset() const {
            return buildingYOffset;
        }

        //NEW: it gets the current min/max building heights
        float GetMinBuildingHeight() const { return minBuildingHeight; }
        float GetMaxBuildingHeight() const { return maxBuildingHeight; }

    private:
        std::vector<Building> buildings;
        std::vector<Street> streets;
        Mesh* streetMesh;

        int citySize;          //it is the number of blocks in the grid (e.g., 5x5)
        int blockSize;         //it is the size of each block in world units
        float streetWidth;     //it is the width of streets

        //it is the exclusion zone (no buildings in this area)
        glm::vec3 exclusionCenter;
        float exclusionRadius;

        //NEW: Building height range
        float minBuildingHeight;
        float maxBuildingHeight;

        //NEW: Vertical offset for buildings
        float buildingYOffset;

        //it checks if a position is in the exclusion zone
        bool IsInExclusionZone(float x, float z) const {
            if (exclusionRadius <= 0.0f) return false;

            float dx = x - exclusionCenter.x;
            float dz = z - exclusionCenter.z;
            float distSq = dx * dx + dz * dz;
            return distSq < (exclusionRadius * exclusionRadius);
        }
    };

}