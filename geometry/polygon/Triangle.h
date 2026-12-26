#pragma once

#include "geometry/core/Point.h"

#include <array>
#include <cstddef>

namespace Tensor {

    // One triangle cut out of a polygon.
    struct Triangle {
        std::array<Point, 3> Points;
        std::array<std::size_t, 3> OriginalIndexes{};   // positions of the corners in the polygon

        double Area() const;
    };
}
