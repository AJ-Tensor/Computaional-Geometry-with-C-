#include "Linesegment.h"
#include "Vector.h"
#include "Point.h"
#include <iostream>

using namespace std;
namespace Tensor {
    LineSegment::LineSegment() {}
    LineSegment::LineSegment(Point startPoint, Vector direction) :StartPoint{ startPoint }, EndPoint{ startPoint + direction } {}
    LineSegment::LineSegment(Point startPoint, Point endPoint) :StartPoint{ startPoint }, EndPoint{ endPoint } {}
    LineSegment::~LineSegment() {}

    void LineSegment::print() {
        cout << "Printing LineSegment " << endl;
        cout << "\tStartPoint: ( " << StartPoint.getX() << ", " << StartPoint.getY() << ", " << StartPoint.getZ() << " )" << endl;
        cout << "\tEndPoint: ( " << EndPoint.getX() << ", " << EndPoint.getY() << ", " << EndPoint.getZ() << " )" << endl;
    }

    Point LineSegment::GetStartPoint() const {
        return this->StartPoint;
    }
    Point LineSegment::GetEndPoint() const {
        return this->EndPoint;
    }

    Vector LineSegment::GetDirection() const {
        return Vector{ this->GetEndPoint() - this->GetStartPoint() };
    }
}

