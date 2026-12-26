#pragma once

#include "geometry/core/Point.h"
#include "geometry/core/Vector.h"

#include <iosfwd>

namespace Tensor {

    // The straight piece between two points. Both ends may be the same point.
    class LineSegment {
    public:
        LineSegment() = default;
        LineSegment(const Point& start, const Point& end) : Start{ start }, End{ end } {}
        LineSegment(const Point& start, const Vector& offset) : Start{ start }, End{ start + offset } {}

        const Point& GetStartPoint() const { return Start; }
        const Point& GetEndPoint() const { return End; }
        Vector GetDirection() const { return End - Start; }

    private:
        Point Start;
        Point End;
    };

    std::ostream& operator<<(std::ostream& os, const LineSegment& segment);
}
