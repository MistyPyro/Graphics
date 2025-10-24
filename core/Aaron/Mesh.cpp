#include "Mesh.h"
#include "../ew/external/glad.h"

namespace myLib {

    Mesh::Mesh(const MeshData& meshData) {
        m_numVertices = meshData.vertices.size();
        m_numIndices = meshData.indices.size();


        // Generate and bind VAO
        glGenVertexArrays(1, &m_vao);
        glBindVertexArray(m_vao);

        // Generate and fill VBO
        glGenBuffers(1, &m_vbo);
        glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
        glBufferData(GL_ARRAY_BUFFER,
            meshData.vertices.size() * sizeof(Vertex),
            meshData.vertices.data(),
            GL_STATIC_DRAW);

        // Generate and fill EBO
        glGenBuffers(1, &m_ebo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER,
            meshData.indices.size() * sizeof(unsigned int),
            meshData.indices.data(),
            GL_STATIC_DRAW);

        // Attribute 0: Position (vec3)
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
        glEnableVertexAttribArray(0);

        // Attribute 1: Normal (vec3)
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
        glEnableVertexAttribArray(1);

        // Attribute 2: UV (vec2)
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, uv));
        glEnableVertexAttribArray(2);

        // Unbind VAO
        glBindVertexArray(0);
    }

    Mesh::~Mesh() {
        // Delete OpenGL resources
        glDeleteVertexArrays(1, &m_vao);
        glDeleteBuffers(1, &m_vbo);
        glDeleteBuffers(1, &m_ebo);
    }

    void Mesh::draw(bool drawAsPoints) {
        // Bind VAO
        glBindVertexArray(m_vao);

        // Draw call
        if (drawAsPoints) {
            glDrawElements(GL_POINTS, m_numIndices, GL_UNSIGNED_INT, 0);
        }
        else {
            glDrawElements(GL_TRIANGLES, m_numIndices, GL_UNSIGNED_INT, 0);
        }

        // Unbind VAO
        glBindVertexArray(0);
    }
}