#include "Triangle.h"

using namespace Tensor;
Triangle::Triangle(vector<Point>& points) {
	if (!points.empty()) {
		for (auto pt : points)
		{
			TrianglePoints.push_back(pt);
		}
	}
}

Triangle::~Triangle() {

}
