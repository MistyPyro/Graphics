#include "TrafficManager.h"
#include <cstdlib>

namespace myLib {

    TrafficManager::TrafficManager(CityGenerator* city)
        : city(city), spawnTimer(0), spawnInterval(2.0f), maxCars(20) {
    }

    void TrafficManager::Update(float deltaTime) {
      
        for (auto it = cars.begin(); it != cars.end();) {
            (*it)->Update(deltaTime);

            //it removes cars that reached target
            if ((*it)->HasReachedTarget()) {
                delete* it;
                it = cars.erase(it);
            }
            else {
                ++it;
            }
        }

        //it spawn a new cars
        spawnTimer += deltaTime;
        if (spawnTimer >= spawnInterval && cars.size() < maxCars) {
            SpawnCar();
            spawnTimer = 0;
        }
    }

    void TrafficManager::SpawnCar() {
        auto& streets = city->GetStreets();
        if (streets.empty()) return;

        //it picks a random street
        int streetIdx = rand() % streets.size();
        const Street& street = streets[streetIdx];

        //it picks a random direction
        glm::vec3 startPos = (rand() % 2 == 0) ? street.start : street.end;
        glm::vec3 endPos = (startPos == street.start) ? street.end : street.start;

        //it adds an offset to side of street
        glm::vec3 sideways = glm::normalize(glm::cross(endPos - startPos, glm::vec3(0, 1, 0)));
        startPos += sideways * (street.width * 0.25f);
        endPos += sideways * (street.width * 0.25f);

        startPos.y = 0.5f; //it makes it hover above ground
        endPos.y = 0.5f;

        float speed = 5.0f + (rand() % 5); // it pircks a random time between 5-10 units/sec

        cars.push_back(new Car(startPos, endPos, speed));
    }

    void TrafficManager::Render(Shader& shader) {
        for (auto* car : cars) {
            car->Render(shader);
        }
    }

}