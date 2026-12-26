#pragma once

#include "geometry/core/Point.h"
#include "geometry/core/Vector.h"

#include <iosfwd>

namespace Tensor {

    // An infinite plane: every X with  normal . X = constant.  The normal is never zero.
    class Plane {
    public:
        // Throws std::invalid_argument if the normal is zero.
        Plane(const Vector& normal, const Point& pointOnPlane);

        // The plane through three points. Throws std::invalid_argument if they are on one line.
        Plane(const Point& a, const Point& b, const Point& c);

        const Vector& getPlaneNormal() const { return Normal; }
        const Point& getPlanePoint() const { return Origin; }
        double getPlaneConst() const { return Constant; }

    private:
        Vector Normal;
        Point Origin;
        double Constant;
    };

    std::ostream& operator<<(std::ostream& os, const Plane& plane);
}
