#pragma once

#include "geometry/core/Point.h"
#include "geometry/core/Vector.h"

#include <iosfwd>
#include <vector>

namespace Tensor {

    // ---- 2D (XY plane, Z is ignored) ----------------------------------------------------------

    // Which way does the path a -> b -> c turn?
    enum class Turn { Left, Right, Collinear };
    Turn GetTurn(const Point& a, const Point& b, const Point& c);

    // Where is c, seen from someone walking from a to b?
    enum class PointPosition {
        Left,
        Right,
        Behind,        // on the line, before a
        Origin,        // at a
        Between,       // on the line, between a and b
        Destination,   // at b
        Beyond         // on the line, after b
    };
    PointPosition ClassifyPoint(const Point& a, const Point& b, const Point& c);
    std::ostream& operator<<(std::ostream& os, PointPosition position);

    // Area enclosed by the points in order: positive if counter-clockwise, negative if clockwise.
    double SignedArea(const std::vector<Point>& points);

    // ---- 3D -----------------------------------------------------------------------------------

    double TriangleArea(const Point& a, const Point& b, const Point& c);

    // The zero vector counts as collinear with everything.
    bool Collinear(const Vector& a, const Vector& b);
    bool Collinear(const Point& a, const Point& b, const Point& c);

    bool Coplanar(const Vector& a, const Vector& b, const Vector& c);
    bool Coplanar(const Point& a, const Point& b, const Point& c, const Point& d);
}
