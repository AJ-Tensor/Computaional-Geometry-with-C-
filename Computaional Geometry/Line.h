#pragma once
#include "Vector.h"
#include "Point.h"

namespace Tensor {
    class Line {
        friend ostream& operator<<(ostream& os, const Line line);
    private:
        Point Origin;
        Vector Direction;
    public:
        Line(Point origin, Vector direction);
        Line(Vector dirVec1, Vector dirVec2);
        Line(Point pt1, Point pt2);
        ~Line();
        void print();

        Point GetPoint() const;
        Vector GetDirection() const;

    };
}
