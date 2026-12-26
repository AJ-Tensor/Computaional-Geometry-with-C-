#pragma once

#include "geometry/polygon/Polygon.h"
#include "geometry/polygon/Triangle.h"

#include <vector>

namespace Tensor {

    // Splits a polygon with n corners into n - 2 triangles by ear clipping.
    //
    // Three neighbouring corners (previous, current, next) form an "ear" when
    //   1. the corner at `current` points outward, and
    //   2. no other corner lies inside the triangle previous-current-next.
    // Cut the ear off, and repeat until 3 corners are left. The worst case is O(n^3).
    //
    // Throws std::invalid_argument when no ear can be found, for example because the polygon
    // crosses itself. A self-crossing polygon is not always detected.
    std::vector<Triangle> Triangulate(const Polygon& polygon);
}
