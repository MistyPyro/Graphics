#pragma once
#include "Vertex.h"

namespace myLib {

	struct BuildingData {
		glm::vec3 position;
		glm::vec3 size;  // width, height, depth
		glm::vec3 color;
	};

	MeshData createBuilding(float width, float height, float depth,
		int windowRows, int windowCols);

	//creates shpere 
	MeshData createSphere(float radius, int segments);

	//creates cyleder 
	MeshData createCylinder(float height, float radius, int segments);

	//creates plane
	MeshData createPlane(float width, float height, int subdivisions);

	//creates torus
	MeshData createTorus(float mainRadius, float radius, int mainSegment, int segment);

	//it creates a cube mesh
	MeshData createCube(float size);
}