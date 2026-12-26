#pragma once
#include "Point.h"
using namespace std;
namespace Tensor {
	class PolygonVertex
	{
	public:
		Point current;
		Point* previous;
		Point* next;
		PolygonVertex(Point current, Point* prev, Point* next);
		~PolygonVertex();
	};
}

