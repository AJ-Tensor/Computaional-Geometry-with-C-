#include "Polygon.h"
#include "Vector.h"
#include "Helper.h"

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
	int currInd = 0;
	while (vArray.size() > 3)
	{
		auto prev = *vArray[currInd].previous;
		auto current = vArray[currInd].current;
		auto next = *vArray[currInd].next;

		Vector prev_curr = current - prev;
		Vector curr_next = next - current;
		Vector next_prev = prev - next;
		bool IsNotEar = false;
		auto interiorCheck = curr_next.crossProduct(prev_curr).getZ();
		if (interiorCheck > 0) {
			for (size_t j = currInd + 2; j < vArray.size() - 1; j++)
			{
				Vector prevTemp = vArray[j].current - prev;
				Vector currentTemp = vArray[j].current - current;
				Vector nextTemp = vArray[j].current - next;
				auto prevCheck = prevTemp.crossProduct(prev_curr).getZ();
				auto currentCheck = currentTemp.crossProduct(curr_next).getZ();
				auto nextCheck = nextTemp.crossProduct(next_prev).getZ();
				bool inside = (prevCheck > 0 && currentCheck > 0 && nextCheck > 0) || (prevCheck < 0 && currentCheck < 0 && nextCheck < 0);
				if (inside) {
					IsNotEar = true;
					break;
				}
			}
		}
		else {
			IsNotEar = true;
		}
		if (IsNotEar) {
			currInd++;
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
			auto prevIdex = getCircularIndex(currInd-1,vArray.size());
			auto nextIdex = getCircularIndex(currInd+1,vArray.size());

			vArray[nextIdex].previous = vArray[currInd].previous;
			vArray[prevIdex].next = vArray[currInd].next;
			vArray.erase(vArray.begin() + currInd);
			currInd = 0;
			if (vArray.size() == 3) {
				vector<Point> lastPoints{ vArray[0].current,vArray[1].current,vArray[2].current };
				Triangle lastTriangle{ lastPoints };
				auto cI = FindIndex(this->vertexArray, vArray[0].current);
				auto nI = FindIndex(this->vertexArray, vArray[1].current);
				auto pI = FindIndex(this->vertexArray, vArray[2].current);
				vector<int> lastTriInd{ cI,nI,pI };
				lastTriangle.OriginalIndexes = lastTriInd;
				triangles.push_back(lastTriangle);
			}
		}
	}
	return triangles;
}

