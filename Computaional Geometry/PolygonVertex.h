#pragma once
#include "Point.h"
using namespace std;
namespace Tensor {
	class PolygonVertex
	{
	private:
		Point current;
		Point* previous;
		Point* next;
	public:
		PolygonVertex(Point current, Point* prev, Point* next);
		~PolygonVertex();
	};
}

