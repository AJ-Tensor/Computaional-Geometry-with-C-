#include "geometry/core/Point.h"

#include "geometry/core/Tolerance.h"

#include <ostream>

namespace Tensor {

    bool Point::operator==(const Point& other) const {
        return X == other.X && Y == other.Y && Z == other.Z;
    }

    bool Point::operator!=(const Point& other) const {
        return !(*this == other);
    }

    Vector Point::operator-(const Point& other) const {
        return Vector(X - other.X, Y - other.Y, Z - other.Z);
    }

    Point Point::operator+(const Vector& offset) const {
        return Point(X + offset.getX(), Y + offset.getY(), Z + offset.getZ());
    }

    Point Point::operator-(const Vector& offset) const {
        return Point(X - offset.getX(), Y - offset.getY(), Z - offset.getZ());
    }

    bool AlmostEqual(const Point& a, const Point& b) {
        return AlmostEqual(a.getX(), b.getX()) && AlmostEqual(a.getY(), b.getY()) && AlmostEqual(a.getZ(), b.getZ());
    }

    std::ostream& operator<<(std::ostream& os, const Point& pt) {
        return os << "Point(" << pt.getX() << ", " << pt.getY() << ", " << pt.getZ() << ")";
    }
}
