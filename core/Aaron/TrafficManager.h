#pragma once
#include <vector>
#include <glm/glm.hpp>

//it is the forward declarations
namespace myLib {
    class Model;
    class CityGenerator;
}

class Shader;

namespace myLib {

    //it is the vehicle structure
    struct Vehicle {
        glm::vec3 position;
        glm::vec3 velocity;
        float rotation;
        int pathIndex;
        Model* model;
        glm::vec3 scale;
        float dissolveAmount; //it is for dissolve animation (0.0 = visible, 1.0 = fully dissolved)
        bool isDissolving; //it is true when actively dissolving
    };

    //it is the pedestrian structure
    struct Pedestrian {
        glm::vec3 position;
        glm::vec3 velocity;
        float rotation;
        Model* model;
        glm::vec3 scale;
        float dissolveAmount; //it is for dissolve animation (0.0 = visible, 1.0 = fully dissolved)
        bool isDissolving; //it is true when actively dissolving
    };

    //it is the traffic manager class
    class TrafficManager {
    public:
        TrafficManager(CityGenerator* cityGen);
        ~TrafficManager();

        void Update(float deltaTime);
        void Render(Shader& shader);
        void RenderWithDissolve(Shader& normalShader, Shader& dissolveShader);

        //it toggles traffic visibility with dissolve animation
        void SetTrafficVisible(bool visible);
        bool IsTrafficVisible() const { return trafficVisible; }

        //it checks if dissolve animation is complete
        bool IsDissolveComplete() const;

    private:
        void LoadModels();

        CityGenerator* city;
        std::vector<Model*> vehicleModels;
        std::vector<Model*> pedestrianModels;

        std::vector<Vehicle> vehicles;
        std::vector<Pedestrian> pedestrians;

        bool trafficVisible; //it is the target visibility state
        bool currentlyVisible; //it is the current actual visibility state
        float dissolveSpeed; //it is how fast the dissolve animation plays (units per second)
    };

} // namespace myLib