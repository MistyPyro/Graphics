#include "MeshGenerator.h"
#include <glm/gtc/constants.hpp>
#include <cmath>


namespace myLib {

    MeshData createPlane(float width, float height, int subdivisions) 
    {
        MeshData meshData;
        int rows = subdivisions + 1;
        int cols = subdivisions + 1;
        float xStep = width / subdivisions;
        float zStep = height / subdivisions;

        for (int row = 0; row < rows; row++)
        {
            for (int col = 0; col < cols; col++)
            {
                Vertex vertex;

                vertex.pos.x = -width / 2.0f + col * xStep;
                vertex.pos.y = 0.0f;
                vertex.pos.z = -height / 2.0f + row * zStep;

                vertex.normal = glm::vec3(0.0f, 1.0f, 0.0f);

                vertex.uv.x = (float)col / subdivisions;
                vertex.uv.y = (float)row / subdivisions;

                meshData.vertices.push_back(vertex);
            }
        }
    
        for (int row = 0; row < subdivisions; row++)
        {
            for (int col = 0; col < subdivisions; col++)
            {
                int topLeft = row * cols + col;
                int topRight = topLeft + 1;
                int bottomLeft = (row + 1) * cols + col;
                int bottomRight = bottomLeft + 1;

                meshData.indices.push_back(topLeft);
                meshData.indices.push_back(bottomLeft);
                meshData.indices.push_back(topRight);

                meshData.indices.push_back(topRight);
                meshData.indices.push_back(bottomLeft);
                meshData.indices.push_back(bottomRight);
            }
        }
        return meshData;
    }

    MeshData createSphere(float radius, int segments) {
        MeshData meshData;

        int latSeg = segments;
        int longSeg = segments;

        for (int lat = 0; lat <= latSeg; lat++)
        {
            float phi = glm::pi<float>() * (float)lat / latSeg;

            for (int lon = 0; lon <= longSeg; lon++)
            {
                float theta = 2.0f * glm::pi<float>() * (float)lon / longSeg;

                Vertex vertex;

                vertex.pos.x = radius * sin(phi) * cos(theta);
                vertex.pos.y = radius * cos(phi);
                vertex.pos.z = radius * sin(phi) * sin(theta);

                vertex.normal = glm::normalize(vertex.pos);

                vertex.uv.x = (float)lon / longSeg;
                vertex.uv.y = (float)lat / latSeg;

                meshData.vertices.push_back(vertex);
            }
        }

        for (int lat = 0; lat < latSeg; lat++)
        {
            for (int lon = 0; lon < longSeg; lon++)
            {
                int current = lat * (longSeg + 1) + lon;
                int next = current + longSeg + 1;

                meshData.indices.push_back(current);
                meshData.indices.push_back(next);
                meshData.indices.push_back(current + 1);
                meshData.indices.push_back(current + 1);
                meshData.indices.push_back(next);
                meshData.indices.push_back(next + 1);
            }
        }

        return meshData;
    }

    MeshData createCylinder(float height, float radius, int segments) {
        MeshData meshData;

        for (int ring = 0; ring <= 1; ring++)
        {
            float y = ring * height - height / 2.0f;

            for (int i = 0; i <= segments; i++)
            {
                float theta = 2.0f * glm::pi<float>() * (float)i / segments;

                Vertex vertex;
                vertex.pos.x = radius * cos(theta);
                vertex.pos.y = y;
                vertex.pos.z = radius * sin(theta);

                vertex.normal = glm::normalize(glm::vec3(vertex.pos.x, 0.0f, vertex.pos.z));

                vertex.uv.x = (float)i / segments;
                vertex.uv.y = (float)ring;

                meshData.vertices.push_back(vertex);
            }
        }

        for (int i = 0; i < segments; i++)
        {
            int bottomLeft = i;
            int bottomRight = i + 1;
            int topLeft = i + (segments + 1);
            int topRight = i + 1 + (segments + 1);

            meshData.indices.push_back(bottomLeft);
            meshData.indices.push_back(topLeft);
            meshData.indices.push_back(bottomRight);
            meshData.indices.push_back(bottomRight);
            meshData.indices.push_back(topLeft);
            meshData.indices.push_back(topRight);
        }

        int topCenteri = meshData.vertices.size();
        Vertex topCenter;
        topCenter.pos = glm::vec3(0.0f, height / 2.0f, 0.0f);
        topCenter.normal = glm::vec3(0.0f, 1.0f, 0.0f);
        topCenter.uv = glm::vec2(0.5f, 0.5f);
        meshData.vertices.push_back(topCenter);

        for (int i = 0; i < segments; i++)
        {
            float theta = 2.0f * glm::pi<float>() * (float)i / segments;
            float theta2 = 2.0f * glm::pi<float>() * (float)(i + 1) / segments;

            Vertex v1, v2;
            v1.pos = glm::vec3(radius * cos(theta), height / 2.0f, radius * sin(theta));
            v2.pos = glm::vec3(radius * cos(theta2), height / 2.0f, radius * sin(theta2));

            v1.normal = glm::vec3(0.0f, 1.0f, 0.0f);
            v2.normal = glm::vec3(0.0f, 1.0f, 0.0f);

            v1.uv = glm::vec2(0.5f + 0.5f * cos(theta), 0.5f + 0.5f * sin(theta));
            v2.uv = glm::vec2(0.5f + 0.5f * cos(theta2), 0.5f + 0.5f * sin(theta2));

            int idx1 = meshData.vertices.size();
            meshData.vertices.push_back(v1);
            meshData.vertices.push_back(v2);

            meshData.indices.push_back(topCenteri);
            meshData.indices.push_back(idx1 + 1);
            meshData.indices.push_back(idx1);

        }

        int bottomCenterI = meshData.vertices.size();
        Vertex bottomCenter;
        bottomCenter.pos = glm::vec3(0.0f, -height / 2.0f, 0.0f);
        bottomCenter.normal = glm::vec3(0.0f, -1.0f, 0.0f);
        bottomCenter.uv = glm::vec2(0.5f, 0.5f);
        meshData.vertices.push_back(bottomCenter);

        for (int i = 0; i < segments; i++)
        {
            float theta = 2.0f * glm::pi<float>() * (float)i / segments;
            float theta2 = 2.0f * glm::pi<float>() * (float)(i + 1) / segments;

            Vertex v1, v2;
            v1.pos = glm::vec3(radius * cos(theta), -height / 2.0f, radius * sin(theta));
            v2.pos = glm::vec3(radius * cos(theta2), -height / 2.0f, radius * sin(theta2));

            v1.normal = glm::vec3(0.0f, -1.0f, 0.0f);
            v2.normal = glm::vec3(0.0f, -1.0f, 0.0f);

            v1.uv = glm::vec2(0.5f + 0.5f * cos(theta), 0.5f + 0.5f * sin(theta));
            v2.uv = glm::vec2(0.5f + 0.5f * cos(theta2), 0.5f + 0.5f * sin(theta2));

            int idx1 = meshData.vertices.size();
            meshData.vertices.push_back(v1);
            meshData.vertices.push_back(v2);

            meshData.indices.push_back(bottomCenterI);
            meshData.indices.push_back(idx1 + 1);
            meshData.indices.push_back(idx1);
        }
        
        return meshData;
    }

    MeshData createTorus(float mainRadius, float radius, int mainSegment, int segment)
    {
        MeshData meshData;

        for (int i = 0; i <= mainSegment; i++)
        {
            float theta = 2.0f * glm::pi<float>() * (float)i / mainSegment;

            for (int j = 0; j <= segment; j++)
            {
                float phi = 2.0f * glm::pi<float>() * (float)j / segment;

                Vertex vertex;

                float tubeCenterX = mainRadius * cos(theta);
                float tubeCenterZ = mainRadius * sin(theta);

                vertex.pos.x = tubeCenterX + radius * cos(phi) * cos(theta);
                vertex.pos.y = radius * sin(phi);
                vertex.pos.z = tubeCenterZ + radius * cos(phi) * sin(theta);

                glm::vec3 tubeCenter(tubeCenterX, 0.0f, tubeCenterZ);
                vertex.normal = glm::normalize(vertex.pos - tubeCenter);

                vertex.uv.x = (float)i / mainSegment;
                vertex.uv.y = (float)j / mainSegment;

                meshData.vertices.push_back(vertex);
            }
        }

        for (int i = 0; i < mainSegment; i++)
        {
            for (int j = 0; j < segment; j++)
            {
                int current = i * (segment + 1) + j;
                int next = current + segment + 1;

                meshData.indices.push_back(current);
                meshData.indices.push_back(next);
                meshData.indices.push_back(current + 1);
                meshData.indices.push_back(current + 1);
                meshData.indices.push_back(next);
                meshData.indices.push_back(next + 1);
            }
        }

        return meshData;
    }

}

