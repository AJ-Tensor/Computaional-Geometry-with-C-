#include "geometry/polygon/Triangle.h"

#include "geometry/operations/Orientation.h"

namespace Tensor {

    double Triangle::Area() const {
        return TriangleArea(Points[0], Points[1], Points[2]);
    }
}
