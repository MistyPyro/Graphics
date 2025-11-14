#pragma once
#include "Vertex.h"
#include "Shader.h"

namespace myLib {

    class Mesh {
    public:
        // the constructor it creates the buffers and uploads the mesh data
        Mesh(const MeshData& meshData);

        // Destructor: Clean up the code/class 
        ~Mesh();

        // Draws the mesh
        void draw(bool drawAsPoints = false);
        void drawModel(Shader &shader);

        Mesh(const Mesh&) = delete; //makes sure the thigns are not copied 
        Mesh& operator=(const Mesh&) = delete;

        std::vector<someTexture> textures;

    private:
        unsigned int m_vao;
        unsigned int m_vbo;
        unsigned int m_ebo;
        unsigned int m_numVertices;
        unsigned int m_numIndices;
    };

}