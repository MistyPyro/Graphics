/*#pragma once
#include "Car.h"
#include "CityGenerator.h"
#include <vector>

namespace myLib {

    class TrafficManager {
    public:
        TrafficManager(CityGenerator* city);

        void Update(float deltaTime);
        void Render(Shader& shader);
        void SpawnCar();

    private:
        CityGenerator* city;
        std::vector<Car*> cars;
        float spawnTimer;
        float spawnInterval;
        int maxCars;
    };

}*/

#pragma once
#include <vector>
#include <glm/glm.hpp>

// Forward declarations
class Shader; 

namespace myLib {
    class CityGenerator;
    class Model;

    struct Vehicle {
        glm::vec3 position;
        glm::vec3 velocity;
        float rotation;
        int pathIndex;
        Model* model;
        glm::vec3 scale;
    };

    struct Pedestrian {
        glm::vec3 position;
        glm::vec3 velocity;
        float rotation;
        Model* model;
        glm::vec3 scale;
    };

    class TrafficManager {
    private:
        CityGenerator* city;
        std::vector<Vehicle> vehicles;
        std::vector<Pedestrian> pedestrians;

        std::vector<Model*> vehicleModels;
        std::vector<Model*> pedestrianModels;

        void LoadModels();

    public:
        TrafficManager(CityGenerator* cityGen);
        ~TrafficManager();

        void Update(float deltaTime);
        void Render(::Shader& shader);
    };

} // namespace myLib