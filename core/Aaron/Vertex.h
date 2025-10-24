#pragma once
#include <glm/glm.hpp>
#include <vector>

namespace myLib {

    // Stores data for a single vertex
    struct Vertex {
        glm::vec3 pos;      // Position in 3D space
        glm::vec3 normal;   // Normal vector (for the lighting)
        glm::vec2 uv;       // Texture coordinates or uv cordnates'
    };

    // Data structure for storing vertices and indices
    struct MeshData {
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;
    };

}