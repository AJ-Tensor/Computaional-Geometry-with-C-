#pragma once

#include "geometry/core/Point.h"
#include "geometry/core/Vector.h"

#include <iosfwd>

namespace Tensor {

    // An infinite line: a point on it plus a direction. The direction is never zero.
    class Line {
    public:
        // Throws std::invalid_argument if the direction is zero.
        Line(const Point& origin, const Vector& direction);

        // The line through two points. Throws std::invalid_argument if they are the same.
        static Line FromPoints(const Point& a, const Point& b);

        const Point& GetPoint() const { return Origin; }
        const Vector& GetDirection() const { return Direction; }

    private:
        Point Origin;
        Vector Direction;
    };

    std::ostream& operator<<(std::ostream& os, const Line& line);
}
