#pragma once
#include "Point.h"
#include "Line.h"
#include "LineSegment.h"
#include "Vector.h"
#include "Projection.h"
#include <cmath>

namespace Tensor {

    class Distance
    {
    public:
        double static PointToLine(const Point& pt, const Line& line)
        {
            Point projectedPt = Projection::PointToLine(pt, line);
            return PointToPoint(projectedPt, pt);
        }

        double static PointToPlane(const Point& pt, const Plane& plane)
        {
            Point projectedPt = Projection::PointToPlane(pt, plane);
            return PointToPoint(projectedPt, pt);
        }

        double static PointToPoint(const Point& pt1, const Point& pt2)
        {
            return sqrt(pow(pt1.getX() - pt2.getX(), 2) + pow(pt1.getY() - pt2.getY(), 2) + pow(pt1.getZ() - pt2.getZ(), 2));
        }
    };
}


