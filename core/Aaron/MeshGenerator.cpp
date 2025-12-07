#include "MeshGenerator.h"
#include <glm/gtc/constants.hpp>
#include <cmath>



namespace myLib {

    //it creates a flat plane mesh centerd at the origin with the width of total width along the x and the heigth of the total depth along the z
    //and the subdivisions being the number of divisions per side
    MeshData createPlane(float width, float height, int subdivisions)
    {
        MeshData meshData;
//        MeshData meshData;
        int rows = subdivisions + 1; //the number of vertex rows 
        int cols = subdivisions + 1; //the number of vertex colums 
        float xStep = width / subdivisions; //the distance between vertices along the x
        float zStep = height / subdivisions; //the distance between vertices along the z

        //it loops to generate the vertices in a grind pattern 
        for (int row = 0; row < rows; row++)
        {
            for (int col = 0; col < cols; col++)
            {
                Vertex vertex;
                //it/they calculate the postions centered at the origin, and they span from -width/2 and width/2
                vertex.pos.x = -width / 2.0f + col * xStep;
                vertex.pos.y = 0.0f; //the plane is flat on the y
                vertex.pos.z = -height / 2.0f + row * zStep;

                //makes all the normal point stright up at a postive y
                vertex.normal = glm::vec3(0.0f, 1.0f, 0.0f);

                //the UV cordinates that range from 0 to 1 across the plane 
                vertex.uv.x = (float)col / subdivisions;
                vertex.uv.y = (float)row / subdivisions;

                meshData.vertices.push_back(vertex);
            }
        }

        //it loops to generate the indices to from trigangles with two per quad 
        for (int row = 0; row < subdivisions; row++)
        {
            for (int col = 0; col < subdivisions; col++)
            {
                //it/they calaculate the four conders of the current quad
                int topLeft = row * cols + col;
                int topRight = topLeft + 1;
                int bottomLeft = (row + 1) * cols + col;
                int bottomRight = bottomLeft + 1;

                //it makes the first triangle with top left, bottom left, top right 
                meshData.indices.push_back(topLeft);
                meshData.indices.push_back(bottomLeft);
                meshData.indices.push_back(topRight);
                //it makes the second trinagle with top right, bottom left, bottom right 
                meshData.indices.push_back(topRight);
                meshData.indices.push_back(bottomLeft);
                meshData.indices.push_back(bottomRight);
            }
        }
        return meshData;
    }

    //it creates the UV sphere mesh that is centered at the origin with the radius being the sphere's radius and the segements being the 
    //number of latitude and lontie divisions making it smoother the more their are 
    MeshData createSphere(float radius, int segments) {
        MeshData meshData;

        int latSeg = segments; //the latitude segments are the horizontal rings 
        int longSeg = segments; //the longitude segments are the verticle slices 

        //it loops and generates the vertices using shperical coordinates 
        for (int lat = 0; lat <= latSeg; lat++)
        {
            //it makes Phi that is an agle of the north pole at 0 to the south pole of PI
            float phi = glm::pi<float>() * (float)lat / latSeg;

            for (int lon = 0; lon <= longSeg; lon++)
            {
                float theta = 2.0f * glm::pi<float>() * (float)lon / longSeg;

                Vertex vertex;

                //it coverts the shperical coordinates to be Cartesian ones of x,y,z
                vertex.pos.x = radius * sin(phi) * cos(theta);
                vertex.pos.y = radius * cos(phi);
                vertex.pos.z = radius * sin(phi) * sin(theta);

                //for a shoere it normalizes it at any point is the nomrializes point 
                vertex.normal = glm::normalize(vertex.pos);

                //it is the UV mapping with the longitude maps to U and latitude maps to V
                vertex.uv.x = (float)lon / longSeg;
                vertex.uv.y = (float)lat / latSeg;

                meshData.vertices.push_back(vertex);
            }
        }
        //it loops and generates the indcies to create the quads with tow triangles in each 
        for (int lat = 0; lat < latSeg; lat++)
        {
            for (int lon = 0; lon < longSeg; lon++)
            {
                //it calcualtes the indices for the current quad's four corners 
                int current = lat * (longSeg + 1) + lon;
                int next = current + longSeg + 1;

                //it is the first trinagle with counter clockwise winding 
                meshData.indices.push_back(current + 1);
                meshData.indices.push_back(next);
                meshData.indices.push_back(current);
                //it is the second trinagle 
                meshData.indices.push_back(next + 1);
                meshData.indices.push_back(next);
                meshData.indices.push_back(current + 1);
            }
        }

        return meshData;
    }
    //it creates the sylinder mesh with its caps that are centerd at the origin with the hieght being the total height along the Y axis and the radius being the radius of 
    //the cylinder and the segments being the number of divisions around the circumfrance 
    MeshData createCylinder(float height, float radius, int segments) {
        MeshData meshData;

        //it loops to/and generates the vertices for the cylders body/the two rings at the top and bottom
        for (int ring = 0; ring <= 1; ring++)
        {
            //it is the y postion that is set to bottom at the -height/2 and the top at hieght/2
            float y = ring * height - height / 2.0f;

            //it creates the/a ring of vertices at the height 
            for (int i = 0; i <= segments; i++)
            {
                //it is/calulates the angle around the cylinder 
                float theta = 2.0f * glm::pi<float>() * (float)i / segments;

                Vertex vertex;
                //it gets/caluclates the postions of the vertexs 
                vertex.pos.x = radius * cos(theta);
                vertex.pos.y = y;
                vertex.pos.z = radius * sin(theta);

                //it the nomral points that are set to be radially outward and are perpendcualr to the y 
                vertex.normal = glm::normalize(glm::vec3(vertex.pos.x, 0.0f, vertex.pos.z));

                //it is the UV where U wraps aroudn and V is 0 at the bottom and 1 at the top 
                vertex.uv.x = (float)i / segments;
                vertex.uv.y = (float)ring;

                meshData.vertices.push_back(vertex);
            }
        }
        //it loops and genertaes the indices for the cyinders body the quads that are between the rings 
        for (int i = 0; i < segments; i++)
        {
            int bottomLeft = i;
            int bottomRight = i + 1;
            int topLeft = i + (segments + 1);
            int topRight = i + 1 + (segments + 1);

            //it creates the two thringle per quad 
            meshData.indices.push_back(bottomLeft);
            meshData.indices.push_back(topLeft);
            meshData.indices.push_back(bottomRight);

            meshData.indices.push_back(bottomRight);
            meshData.indices.push_back(topLeft);
            meshData.indices.push_back(topRight);
        }

        //it is the Top Cap genration with it crates the center vertex for the top cap 
        int topCenteri = meshData.vertices.size();
        Vertex topCenter;
        topCenter.pos = glm::vec3(0.0f, height / 2.0f, 0.0f);
        topCenter.normal = glm::vec3(0.0f, 1.0f, 0.0f); //makes the normal point up
        topCenter.uv = glm::vec2(0.5f, 0.5f); //the center of the UV space 
        meshData.vertices.push_back(topCenter);

        //loops to create a triangular fan for the top cap 
        for (int i = 0; i < segments; i++)
        {
            float theta = 2.0f * glm::pi<float>() * (float)i / segments;
            float theta2 = 2.0f * glm::pi<float>() * (float)(i + 1) / segments;

            //it sets/creates the two vertices on the rim of the top cap 
            Vertex v1, v2;
            v1.pos = glm::vec3(radius * cos(theta), height / 2.0f, radius * sin(theta));
            v2.pos = glm::vec3(radius * cos(theta2), height / 2.0f, radius * sin(theta2));

            //the setting/making of the normals of the top cap
            v1.normal = glm::vec3(0.0f, 1.0f, 0.0f);
            v2.normal = glm::vec3(0.0f, 1.0f, 0.0f);

            //the UV cordinates in the circular pattern of the top cap 
            v1.uv = glm::vec2(0.5f + 0.5f * cos(theta), 0.5f + 0.5f * sin(theta));
            v2.uv = glm::vec2(0.5f + 0.5f * cos(theta2), 0.5f + 0.5f * sin(theta2));

            int idx1 = meshData.vertices.size();
            meshData.vertices.push_back(v1);
            meshData.vertices.push_back(v2);

            //the triangle conntes to the center to the two rims vertices in a counter clockwiser pattern from above
            meshData.indices.push_back(topCenteri);
            meshData.indices.push_back(idx1 + 1);
            meshData.indices.push_back(idx1);

        }

        //the bottom cap the createing of the enter vertex for the bottom cap 
        int bottomCenterI = meshData.vertices.size();
        Vertex bottomCenter;
        bottomCenter.pos = glm::vec3(0.0f, -height / 2.0f, 0.0f);
        bottomCenter.normal = glm::vec3(0.0f, -1.0f, 0.0f); //the normals now point down 
        bottomCenter.uv = glm::vec2(0.5f, 0.5f); //the center 
        meshData.vertices.push_back(bottomCenter);

        //it loops and creates the triangular fan for the bottom cap 
        for (int i = 0; i < segments; i++)
        {
            float theta = 2.0f * glm::pi<float>() * (float)i / segments;
            float theta2 = 2.0f * glm::pi<float>() * (float)(i + 1) / segments;

            //it creates the two vertices on the rim of the botom cap 
            Vertex v1, v2;
            v1.pos = glm::vec3(radius * cos(theta), -height / 2.0f, radius * sin(theta));
            v2.pos = glm::vec3(radius * cos(theta2), -height / 2.0f, radius * sin(theta2));
            //it crates the normals for the bottom cap 
            v1.normal = glm::vec3(0.0f, -1.0f, 0.0f);
            v2.normal = glm::vec3(0.0f, -1.0f, 0.0f);
            //it makes the UV cordinates in a circular pattern 
            v1.uv = glm::vec2(0.5f + 0.5f * cos(theta), 0.5f + 0.5f * sin(theta));
            v2.uv = glm::vec2(0.5f + 0.5f * cos(theta2), 0.5f + 0.5f * sin(theta2));

            int idx1 = meshData.vertices.size();
            meshData.vertices.push_back(v1);
            meshData.vertices.push_back(v2);
            //the trangle connects center to two rims vertices counter clockwiser from the bottom 
            meshData.indices.push_back(bottomCenterI);
            meshData.indices.push_back(idx1 + 1);
            meshData.indices.push_back(idx1);
        }

        return meshData;
    }
    //it creates the torus mesh centerd at the origin with the mainRadius is the distance from center to tube center (major radius)
    //radius is the  radius of the tube itself (minor radius), the mainSegment is the number of divisions around the main circle
    // and the segment is the number of divisions around the tube 
    MeshData createTorus(float mainRadius, float radius, int mainSegment, int segment)
    {
        MeshData meshData;
        //it loops and gerneats the vertices using two angualr values 
        for (int i = 0; i <= mainSegment; i++)
        {
            //creates/set theta to be the agle around the main circle 0 to 2*PI
            float theta = 2.0f * glm::pi<float>() * (float)i / mainSegment;

            for (int j = 0; j <= segment; j++)
            {
                //creates/sets phi to be the angle around the tube of 0 to 2*PI
                float phi = 2.0f * glm::pi<float>() * (float)j / segment;

                Vertex vertex;

                //it calculates the center of the tubr at this angle 
                float tubeCenterX = mainRadius * cos(theta);
                float tubeCenterZ = mainRadius * sin(theta);

                //it calcualtes the vertex postions on the tubes surface 
                vertex.pos.x = tubeCenterX + radius * cos(phi) * cos(theta);
                vertex.pos.y = radius * sin(phi); //it is the tubes extends up/down
                vertex.pos.z = tubeCenterZ + radius * cos(phi) * sin(theta);

                //makes the normals poitns radially outwars from the tube center 
                glm::vec3 tubeCenter(tubeCenterX, 0.0f, tubeCenterZ);
                vertex.normal = glm::normalize(vertex.pos - tubeCenter);

                //the UV mapping with the U wraps around the main circle and V wraps around the tube
                vertex.uv.x = (float)i / mainSegment;
                vertex.uv.y = (float)j / segment; //mainSegment

                meshData.vertices.push_back(vertex);
            }
        }
        //loops and generaes the indices to create quads with two trinagles each 
        for (int i = 0; i < mainSegment; i++)
        {
            for (int j = 0; j < segment; j++)
            {
                //it calculates the indices for current quad's four corners 
                int current = i * (segment + 1) + j;
                int next = current + segment + 1;

                //it makes the first triangle with counter-clockwise winding for outward-facing normal
                meshData.indices.push_back(current);
                meshData.indices.push_back(current + 1);
                meshData.indices.push_back(next);
                //it makes the second triangle
                meshData.indices.push_back(current + 1);
                meshData.indices.push_back(next + 1);
                meshData.indices.push_back(next);
            }
        }

        return meshData;
    }


    MeshData createBuilding(float width, float height, float depth,
        int windowRows, int windowCols) {
        MeshData meshData;

        // create a box with UV coordinates mapped for windows
        // Front face vertices
        float halfW = width / 2.0f;
        float halfD = depth / 2.0f;


        auto addFace = [&](glm::vec3 p1, glm::vec3 p2, glm::vec3 p3, glm::vec3 p4,
            glm::vec3 normal) {
                int startIdx = meshData.vertices.size();

                Vertex v1, v2, v3, v4;
                v1.pos = p1; v1.normal = normal; v1.uv = glm::vec2(0, 0);
                v2.pos = p2; v2.normal = normal; v2.uv = glm::vec2(1, 0);
                v3.pos = p3; v3.normal = normal; v3.uv = glm::vec2(1, 1);
                v4.pos = p4; v4.normal = normal; v4.uv = glm::vec2(0, 1);

                meshData.vertices.push_back(v1);
                meshData.vertices.push_back(v2);
                meshData.vertices.push_back(v3);
                meshData.vertices.push_back(v4);

                //the two triangles
                meshData.indices.push_back(startIdx);
                meshData.indices.push_back(startIdx + 1);
                meshData.indices.push_back(startIdx + 2);

                meshData.indices.push_back(startIdx);
                meshData.indices.push_back(startIdx + 2);
                meshData.indices.push_back(startIdx + 3);
            };

        //it is the front face
        addFace(
            glm::vec3(-halfW, 0, halfD),
            glm::vec3(halfW, 0, halfD),
            glm::vec3(halfW, height, halfD),
            glm::vec3(-halfW, height, halfD),
            glm::vec3(0, 0, 1)
        );

        //it is the back face
        addFace(
            glm::vec3(halfW, 0, -halfD),
            glm::vec3(-halfW, 0, -halfD),
            glm::vec3(-halfW, height, -halfD),
            glm::vec3(halfW, height, -halfD),
            glm::vec3(0, 0, -1)
        );

        //it is the left face
        addFace(
            glm::vec3(-halfW, 0, -halfD),
            glm::vec3(-halfW, 0, halfD),
            glm::vec3(-halfW, height, halfD),
            glm::vec3(-halfW, height, -halfD),
            glm::vec3(-1, 0, 0)
        );

        //it is the right face
        addFace(
            glm::vec3(halfW, 0, halfD),
            glm::vec3(halfW, 0, -halfD),
            glm::vec3(halfW, height, -halfD),
            glm::vec3(halfW, height, halfD),
            glm::vec3(1, 0, 0)
        );

        //it is the top face (roof)
        addFace(
            glm::vec3(-halfW, height, halfD),
            glm::vec3(halfW, height, halfD),
            glm::vec3(halfW, height, -halfD),
            glm::vec3(-halfW, height, -halfD),
            glm::vec3(0, 1, 0)
        );

        return meshData;
    }

    //it creates a cube mesh
    MeshData createCube(float size) {
        MeshData meshData;
        float s = size / 2.0f;

        //it defines the 8 vertices of the cube
        glm::vec3 vertices[8] = {
            glm::vec3(-s, -s, -s), //it is 0: left-bottom-back
            glm::vec3(s, -s, -s), //it is 1: right-bottom-back
            glm::vec3(s,  s, -s), //it is 2: right-top-back
            glm::vec3(-s,  s, -s), //it is 3: left-top-back
            glm::vec3(-s, -s,  s), //it is 4: left-bottom-front
            glm::vec3(s, -s,  s), //it is 5: right-bottom-front
            glm::vec3(s,  s,  s), //it is 6: right-top-front
            glm::vec3(-s,  s,  s)  //it is 7: left-top-front
        };

        //it defines the 6 faces (each face has 2 triangles = 6 vertices)
        int indices[36] = {
            //it is back face
            0, 1, 2,  2, 3, 0,
            //it is front face
            4, 6, 5,  6, 4, 7,
            //it is left face
            4, 0, 3,  3, 7, 4,
            //it is right face
            1, 5, 6,  6, 2, 1,
            //it is bottom face
            4, 5, 1,  1, 0, 4,
            //it is top face
            3, 2, 6,  6, 7, 3
        };

        //it creates vertices with normals
        for (int i = 0; i < 36; i++) {
            Vertex vertex;
            vertex.pos = vertices[indices[i]]; //it uses 'pos' not 'Position'

            //it calculates normals based on which face
            if (i < 6) vertex.normal = glm::vec3(0, 0, -1);       //it is back
            else if (i < 12) vertex.normal = glm::vec3(0, 0, 1);  //it is front
            else if (i < 18) vertex.normal = glm::vec3(-1, 0, 0); //it is left
            else if (i < 24) vertex.normal = glm::vec3(1, 0, 0);  //it is right
            else if (i < 30) vertex.normal = glm::vec3(0, -1, 0); //it is bottom
            else vertex.normal = glm::vec3(0, 1, 0);               //it is top

            vertex.uv = glm::vec2(0.0f, 0.0f); //it uses 'uv' not 'TexCoord'

            meshData.vertices.push_back(vertex);
        }

        return meshData;
    }

}

