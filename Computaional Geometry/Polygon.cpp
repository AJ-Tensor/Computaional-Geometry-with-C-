#include "Polygon.h"
#include "Vector.h"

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


vector<Triangle> Polygon::PolygonTriangulization() {
	auto vArray = this->vertexArray;
	vector<Triangle> triangles;
	bool keepMoving = true;
	while (true) {

		for (int i = 0; i < vArray.size(); i++) {
			auto prev = *vArray[i].previous;
			auto current = vArray[i].current;
			auto next = *vArray[i].next;

			Vector vec1 = next - current;
			Vector vec2 = current - prev;

			if (vec1.crossProduct(vec2).getZ() > 0) {

			}
		}
	}
}