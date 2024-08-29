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
		int FindIndex(vector<PolygonVertex> vertexes, Point point) {
			for (size_t i = 0; i < vertexes.size(); i++)
			{
				if (vertexes[i].current == point) {
					return i;
				}
			}
			return -1;
		}
	};
}


