#include "geometry/core/Plane.h"

#include "geometry/operations/Orientation.h"

#include <ostream>
#include <stdexcept>

namespace Tensor {

    namespace {
        Vector NormalOf(const Point& a, const Point& b, const Point& c) {
            if (Collinear(a, b, c)) {
                throw std::invalid_argument("Three points on one line do not define a plane");
            }
            return (b - a).crossProduct(c - a);
        }
    }

    Plane::Plane(const Vector& normal, const Point& pointOnPlane)
        : Normal{ normal }, Origin{ pointOnPlane }, Constant{ normal.dotProduct(pointOnPlane.ToVector()) } {
        if (!normal.HasDirection()) {
            throw std::invalid_argument("A plane needs a normal that is not zero");
        }
    }

    Plane::Plane(const Point& a, const Point& b, const Point& c) : Plane(NormalOf(a, b, c), a) {}

    std::ostream& operator<<(std::ostream& os, const Plane& plane) {
        return os << "Plane(normal " << plane.getPlaneNormal() << ", through " << plane.getPlanePoint() << ")";
    }
}
