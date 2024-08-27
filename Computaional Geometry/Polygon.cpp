#include "Polygon.h"

using namespace Tensor;

Polygon::Polygon(std::vector<Point>& pointList) {
	if (!pointList.empty()) {
		int listSize = pointList.size();
		for (int i = 0; i < pointList.size(); i++) {
			if (i == 0) {
				vertexArray.push_back(PolygonVertex(pointList[i], &pointList[listSize - 1], &pointList[i + 1]));
			}
			else if (i == pointList.size() - 1) {
				vertexArray.push_back(PolygonVertex(pointList[i], &pointList[i - 1], &pointList[0]));
			}
			else {
				vertexArray.push_back(PolygonVertex(pointList[i], &pointList[i - 1], &pointList[i + 1]));
			}
		}
	}
}
Polygon::~Polygon() {

}

vector<PolygonVertex> Polygon::GetVertexArray() {
	return this->vertexArray;
}