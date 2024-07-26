#pragma once

#include "Vector.h"
#include "Point.h"

namespace Tensor {
    class LineSegment {
    private:
        Point StartPoint;
        Point EndPoint;
    public:
        LineSegment();
        LineSegment(Point startPoint, Vector direction);
        LineSegment(Point startPoint, Point endPoint);
        ~LineSegment();

        void print();
        Point GetStartPoint() const;
        Point GetEndPoint() const;
        Vector GetDirection() const;
    };
}
