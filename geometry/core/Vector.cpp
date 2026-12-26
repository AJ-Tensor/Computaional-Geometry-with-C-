#include "geometry/core/Vector.h"

#include "geometry/core/Tolerance.h"

#include <cmath>
#include <ostream>
#include <stdexcept>

namespace Tensor {

    bool Vector::operator==(const Vector& other) const {
        return X == other.X && Y == other.Y && Z == other.Z;
    }

    bool Vector::operator!=(const Vector& other) const {
        return !(*this == other);
    }

    Vector Vector::operator+(const Vector& other) const {
        return Vector(X + other.X, Y + other.Y, Z + other.Z);
    }

    Vector Vector::operator-(const Vector& other) const {
        return Vector(X - other.X, Y - other.Y, Z - other.Z);
    }

    Vector Vector::operator-() const {
        return Vector(-X, -Y, -Z);
    }

    Vector Vector::operator*(double scalar) const {
        return Vector(X * scalar, Y * scalar, Z * scalar);
    }

    double Vector::magnitude() const {
        return std::hypot(X, Y, Z);   // unlike sqrt(x*x + ...), does not overflow or underflow early
    }

    double Vector::dotProduct(const Vector& other) const {
        return X * other.X + Y * other.Y + Z * other.Z;
    }

    Vector Vector::crossProduct(const Vector& other) const {
        return Vector(
            Y * other.Z - Z * other.Y,
            Z * other.X - X * other.Z,
            X * other.Y - Y * other.X);
    }

    bool Vector::HasDirection() const {
        const double length = magnitude();
        return length > 0.0 && std::isfinite(length);
    }

    Vector Vector::Normalized() const {
        if (!HasDirection()) {
            throw std::domain_error("A zero-length vector cannot be normalized");
        }
        const double length = magnitude();
        return Vector(X / length, Y / length, Z / length);
    }

    void Vector::Normalize() {
        *this = Normalized();
    }

    double Vector::GetAngleBetween(const Vector& other) const {
        // atan2 is accurate for every angle. acos(dot / lengths) returns NaN when rounding pushes
        // its input just past 1, which happens often for parallel vectors.
        const Vector a = Normalized();
        const Vector b = other.Normalized();
        return std::atan2(a.crossProduct(b).magnitude(), a.dotProduct(b));
    }

    bool AlmostEqual(const Vector& a, const Vector& b) {
        return AlmostEqual(a.getX(), b.getX()) && AlmostEqual(a.getY(), b.getY()) && AlmostEqual(a.getZ(), b.getZ());
    }

    std::ostream& operator<<(std::ostream& os, const Vector& vec) {
        return os << "Vector(" << vec.getX() << ", " << vec.getY() << ", " << vec.getZ() << ")";
    }
}
