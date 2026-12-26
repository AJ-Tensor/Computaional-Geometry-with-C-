#pragma once

#include <iosfwd>

namespace Tensor {

    // A direction with a length. It has no position; positions are Points.
    class Vector {
    public:
        Vector() = default;
        Vector(double x, double y, double z = 0.0) : X{ x }, Y{ y }, Z{ z } {}

        double getX() const { return X; }
        double getY() const { return Y; }
        double getZ() const { return Z; }

        void setX(double x) { X = x; }
        void setY(double y) { Y = y; }
        void setZ(double z) { Z = z; }

        // Exact comparison. Use AlmostEqual for calculated values.
        bool operator==(const Vector& other) const;
        bool operator!=(const Vector& other) const;

        Vector operator+(const Vector& other) const;
        Vector operator-(const Vector& other) const;
        Vector operator-() const;
        Vector operator*(double scalar) const;

        double magnitude() const;
        double dotProduct(const Vector& other) const;
        Vector crossProduct(const Vector& other) const;

        // False for the zero vector (and for infinite or NaN values).
        bool HasDirection() const;

        // Returns a copy with length 1. Throws std::domain_error if there is no direction.
        Vector Normalized() const;
        // Changes this vector to length 1. Throws std::domain_error if there is no direction.
        void Normalize();

        // Angle in radians, from 0 to pi. Throws std::domain_error if either has no direction.
        double GetAngleBetween(const Vector& other) const;

    private:
        double X = 0.0;
        double Y = 0.0;
        double Z = 0.0;
    };

    bool AlmostEqual(const Vector& a, const Vector& b);
    std::ostream& operator<<(std::ostream& os, const Vector& vec);
}
