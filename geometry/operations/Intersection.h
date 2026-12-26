#pragma once

#include "geometry/core/Line.h"
#include "geometry/core/Plane.h"
#include "geometry/core/Point.h"

#include <optional>

// Intersections. The result is empty when the two objects are parallel:
//
//     if (auto line = Intersection::PlaneToPlane(p1, p2)) {
//         std::cout << *line;
//     }
namespace Tensor::Intersection {

    std::optional<Point> LineToPlane(const Line& line, const Plane& plane);
    std::optional<Line> PlaneToPlane(const Plane& a, const Plane& b);
}
