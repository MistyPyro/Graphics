#pragma once
#include "Vertex.h"

namespace myLib {
	//creates shpere 
	MeshData createSphere(float radius, int segments);

	//creates cyleder 
	MeshData createCylinder(float height, float radius, int segments);

	//creates plane
	MeshData createPlane(float width, float height, int subdivisions);

	//creates torus
	MeshData createTorus(float mainRadius, float radius, int mainSegment, int segment);
}