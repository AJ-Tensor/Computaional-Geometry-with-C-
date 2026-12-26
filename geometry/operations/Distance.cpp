#include "geometry/operations/Distance.h"

#include "geometry/operations/Projection.h"

namespace Tensor::Distance {

    double PointToPoint(const Point& a, const Point& b) {
        return (a - b).magnitude();
    }

    double PointToLine(const Point& pt, const Line& line) {
        return PointToPoint(pt, Projection::PointToLine(pt, line));
    }

    double PointToPlane(const Point& pt, const Plane& plane) {
        return PointToPoint(pt, Projection::PointToPlane(pt, plane));
    }
}
