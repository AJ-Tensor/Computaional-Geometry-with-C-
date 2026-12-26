#pragma once

#include "geometry/core/Line.h"
#include "geometry/core/Plane.h"
#include "geometry/core/Point.h"

namespace Tensor::Distance {

    double PointToPoint(const Point& a, const Point& b);
    double PointToLine(const Point& pt, const Line& line);
    double PointToPlane(const Point& pt, const Plane& plane);
}
