#include "geometry/core/Line.h"

#include <ostream>
#include <stdexcept>

namespace Tensor {

    Line::Line(const Point& origin, const Vector& direction) : Origin{ origin }, Direction{ direction } {
        if (!direction.HasDirection()) {
            throw std::invalid_argument("A line needs a direction that is not zero");
        }
    }

    Line Line::FromPoints(const Point& a, const Point& b) {
        return Line(a, b - a);
    }

    std::ostream& operator<<(std::ostream& os, const Line& line) {
        return os << "Line(origin " << line.GetPoint() << ", direction " << line.GetDirection() << ")";
    }
}
