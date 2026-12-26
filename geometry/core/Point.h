#pragma once

#include "geometry/core/Vector.h"

#include <iosfwd>

namespace Tensor {

    // A position. Points and Vectors are different types on purpose:
    //     Point - Point  = Vector   (the way from one to the other)
    //     Point + Vector = Point    (move a point)
    //     Point + Point  does not compile, because it has no geometric meaning.
    class Point {
    public:
        Point() = default;
        Point(double x, double y, double z = 0.0) : X{ x }, Y{ y }, Z{ z } {}

        double getX() const { return X; }
        double getY() const { return Y; }
        double getZ() const { return Z; }

        void setX(double x) { X = x; }
        void setY(double y) { Y = y; }
        void setZ(double z) { Z = z; }

        // Exact comparison. Use AlmostEqual for calculated values.
        bool operator==(const Point& other) const;
        bool operator!=(const Point& other) const;

        Vector operator-(const Point& other) const;
        Point operator+(const Vector& offset) const;
        Point operator-(const Vector& offset) const;

        // The vector from the origin (0, 0, 0) to this point.
        Vector ToVector() const { return Vector(X, Y, Z); }

    private:
        double X = 0.0;
        double Y = 0.0;
        double Z = 0.0;
    };

    bool AlmostEqual(const Point& a, const Point& b);
    std::ostream& operator<<(std::ostream& os, const Point& pt);
}
