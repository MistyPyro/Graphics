#pragma once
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

}