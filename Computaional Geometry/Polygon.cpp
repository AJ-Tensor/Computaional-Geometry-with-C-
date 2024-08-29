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
	while (keepMoving) {

		for (size_t i = 0; i < vArray.size(); i++) {
			auto prev = *vArray[i].previous;
			auto current = vArray[i].current;
			auto next = *vArray[i].next;

			Vector prev_curr = current - prev;
			Vector curr_next = next - current;
			Vector next_prev = prev - next;
			bool continueMainLoop = false;
			auto interiorCheck = curr_next.crossProduct(prev_curr).getZ();
			if (interiorCheck > 0) {
				for (size_t j = i + 2; j < vArray.size() - 1; j++)
				{
					Vector prevTemp = vArray[j].current - prev;
					Vector currentTemp = vArray[j].current - current;
					Vector nextTemp = vArray[j].current - next;
					auto prevCheck = prevTemp.crossProduct(prev_curr).getZ();
					auto currentCheck = currentTemp.crossProduct(curr_next).getZ();
					auto nextCheck = nextTemp.crossProduct(next_prev).getZ();
					bool inside = (prevCheck > 0 && currentCheck > 0 && nextCheck > 0) || (prevCheck < 0 && currentCheck < 0 && nextCheck < 0);
					if (inside) {
						continueMainLoop = true;
						break;
					}
				}
				if (continueMainLoop) {
					continue;
				}
				else {
					vector<Point> trianglePoints{ current,next,prev };
					Triangle currentTriangle{ trianglePoints };
					auto cI = FindIndex(this->vertexArray, current);
					auto nI = FindIndex(this->vertexArray, next);
					auto pI = FindIndex(this->vertexArray, prev);
					vector<int> indexes{ cI,nI,pI };
					currentTriangle.OriginalIndexes = indexes;
					triangles.push_back(currentTriangle);
					if (i == 0) {
						vArray[i + 1].previous = &vArray[vArray.size() - 1].current;
						vArray[vArray.size() - 1].next = &vArray[i + 1].current;
					}
					else if (i == vArray.size() - 1) {
						vArray[0].previous = &vArray[vArray.size() - 2].current;
						vArray[vArray.size() - 2].next = &vArray[0].current;
					}
					else {
						vArray[i + 1].previous = &vArray[i - 1].current;
						vArray[i - 1].next = &vArray[i + 1].current;
					}
					vArray.erase(vArray.begin() + i);
					i=-1;
					keepMoving = vArray.size() != 3;
				}
			}
		}
	}
	return triangles;
}

