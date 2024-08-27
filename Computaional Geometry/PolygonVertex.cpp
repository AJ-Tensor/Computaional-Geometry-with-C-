#include "PolygonVertex.h"
#include "Point.h"
using namespace std;
namespace Tensor {
	PolygonVertex::PolygonVertex(Point current, Point* prev, Point* next) {
		this->current = current;
		this->previous = prev;
		this->next = next;
	}
	PolygonVertex::~PolygonVertex() {
		
	}
}