#pragma once
#include <iostream>
#include <vector>
#include "Point.h"
#include "PolygonVertex.h"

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
	};
}


