#include "geometry/operations/Intersection.h"

#include "geometry/operations/Parallel.h"

namespace Tensor::Intersection {

    // A point on the line is X = L0 + t*d, a point on the plane satisfies n . (X - P0) = 0.
    // Putting the first into the second gives  t = n . (P0 - L0) / (n . d).
    std::optional<Point> LineToPlane(const Line& line, const Plane& plane) {
        if (Parallel::LineToPlane(line, plane)) {
            return std::nullopt;   // n . d is zero: no single intersection point
        }
        const Vector& n = plane.getPlaneNormal();
        const Vector& d = line.GetDirection();
        const double t = n.dotProduct(plane.getPlanePoint() - line.GetPoint()) / n.dotProduct(d);
        return line.GetPoint() + d * t;
    }

    // The line runs along  d = n1 x n2.  With unit normals and n . X = c for both planes, one point
    // on it is  X = (c1 * (n2 x d) + c2 * (d x n1)) / |d|^2.
    std::optional<Line> PlaneToPlane(const Plane& a, const Plane& b) {
        if (Parallel::PlaneToPlane(a, b)) {
            return std::nullopt;
        }
        const Vector n1 = a.getPlaneNormal().Normalized();
        const Vector n2 = b.getPlaneNormal().Normalized();
        const Vector d = n1.crossProduct(n2);

        // Measure from a point on the first plane (so c1 = 0) to keep the numbers small.
        const Point base = a.getPlanePoint();
        const double c2 = n2.dotProduct(b.getPlanePoint() - base);
        const Point onBoth = base + d.crossProduct(n1) * (c2 / d.dotProduct(d));
        return Line(onBoth, d);
    }
}
