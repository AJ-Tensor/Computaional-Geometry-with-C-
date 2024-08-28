#pragma once
#include <iostream>
#include <vector>
#include "Point.h"
#include "PolygonVertex.h"
#include "Triangle.h"

using namespace std;
namespace Tensor {
	class Polygon
	{
	private:
		vector<PolygonVertex> vertexArray;
	public:
		Polygon(std::vector<Point>& pointList);
		~Polygon();
		vector<PolygonVertex> GetVertexArray();
		vector<Triangle> PolygonTriangulization();
	};
}


