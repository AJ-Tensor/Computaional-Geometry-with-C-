#pragma once
#include "Point.h"
#include "vector"
namespace Tensor {
	class Triangle
	{
	public:
		vector<Point> TrianglePoints;
		Triangle(vector<Point>& points);
		~Triangle();
	};
}

