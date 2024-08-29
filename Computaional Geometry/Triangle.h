#pragma once
#include "Point.h"
#include "vector"
namespace Tensor {
	class Triangle
	{
	public:
		vector<int> OriginalIndexes;
		vector<Point> TrianglePoints;
		Triangle(vector<Point>& points);
		~Triangle();
	};
}

