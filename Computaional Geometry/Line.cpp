#include "Line.h"
#include "Vector.h"
#include "Point.h"
#include <iostream>
using namespace std;
namespace Tensor {
    Line::Line(Point origin, Vector direction) :Origin{ origin }, Direction{ direction } {}
    Line::Line(Vector dirVec1, Vector dirVec2) :Origin{ dirVec1 }, Direction{ dirVec2 - dirVec1 } {}
    Line::Line(Point pt1, Point pt2) :Origin{ pt1 }, Direction{ Vector(pt2 - pt1) } {}
    Line::~Line() {}

    void Line::print() {
        cout << "Printing Line " << endl;
        cout << "\tDirection: ( " << Direction.getX() << ", " << Direction.getY() << ", " << Direction.getZ() << " )" << endl;
        cout << "\tOrigin: ( " << Origin.getX() << ", " << Origin.getY() << ", " << Origin.getZ() << " )" << endl;
        //        Origin.print();
        //        Direction.print();
    }

    Point Line::GetPoint() const {
        return this->Origin;
    }
    Vector Line::GetDirection() const {
        return this->Direction;
    }

    ostream& operator<<(ostream& os, const Line line) {
        os << "\tDirection: ( " << line.Direction.getX() << ", " << line.Direction.getY() << ", " << line.Direction.getZ() << " )" << endl;
        os <<  "\tOrigin: ( " << line.Origin.getX() << ", " << line.Origin.getY() << ", " << line.Origin.getZ() << " )" << endl;
        return os;
    }
}

