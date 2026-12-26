#include "geometry/core/LineSegment.h"

#include <ostream>

namespace Tensor {

    std::ostream& operator<<(std::ostream& os, const LineSegment& segment) {
        return os << "LineSegment(" << segment.GetStartPoint() << " to " << segment.GetEndPoint() << ")";
    }
}
