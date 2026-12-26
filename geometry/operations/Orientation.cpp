#include "geometry/operations/Orientation.h"

#include "geometry/core/Tolerance.h"

#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <limits>
#include <ostream>

namespace Tensor {

    namespace {
        // Subtracting two coordinates can lose about this much, so shapes far away from the origin
        // need a slightly larger limit.
        double CoordinateNoise(std::initializer_list<Point> points) {
            double largest = 0.0;
            for (const Point& p : points) {
                largest = std::max({ largest, std::fabs(p.getX()), std::fabs(p.getY()), std::fabs(p.getZ()) });
            }
            return 4.0 * std::numeric_limits<double>::epsilon() * largest;
        }

        // |u x v| = |u| |v| sin(angle), so this limit means "the angle is practically zero".
        double CrossLimit(double lengthU, double lengthV, double noise) {
            return kAngularTolerance * lengthU * lengthV + noise * (lengthU + lengthV);
        }

        Point Flat(const Point& p) {
            return Point(p.getX(), p.getY());
        }
    }

    Turn GetTurn(const Point& a, const Point& b, const Point& c) {
        const Vector u = Flat(b) - Flat(a);
        const Vector v = Flat(c) - Flat(a);
        const double cross = u.getX() * v.getY() - u.getY() * v.getX();
        const double limit = CrossLimit(u.magnitude(), v.magnitude(), CoordinateNoise({ Flat(a), Flat(b), Flat(c) }));
        if (cross > limit) return Turn::Left;
        if (cross < -limit) return Turn::Right;
        return Turn::Collinear;
    }

    PointPosition ClassifyPoint(const Point& a, const Point& b, const Point& c) {
        const Vector u = Flat(b) - Flat(a);
        const Vector v = Flat(c) - Flat(a);
        const double lengthU = u.magnitude();
        const double limit = kAngularTolerance * lengthU + CoordinateNoise({ Flat(a), Flat(b), Flat(c) });

        // The end points first: very close to them the turn direction is only noise.
        if (v.magnitude() <= limit) return PointPosition::Origin;
        if ((Flat(c) - Flat(b)).magnitude() <= limit) return PointPosition::Destination;

        switch (GetTurn(a, b, c)) {
        case Turn::Left:  return PointPosition::Left;
        case Turn::Right: return PointPosition::Right;
        case Turn::Collinear: break;
        }
        if (u.dotProduct(v) < 0.0) return PointPosition::Behind;
        return v.magnitude() < lengthU ? PointPosition::Between : PointPosition::Beyond;
    }

    std::ostream& operator<<(std::ostream& os, PointPosition position) {
        switch (position) {
        case PointPosition::Left:        return os << "Left";
        case PointPosition::Right:       return os << "Right";
        case PointPosition::Behind:      return os << "Behind";
        case PointPosition::Origin:      return os << "Origin";
        case PointPosition::Between:     return os << "Between";
        case PointPosition::Destination: return os << "Destination";
        case PointPosition::Beyond:      return os << "Beyond";
        }
        return os;
    }

    double SignedArea(const std::vector<Point>& points) {
        // Shoelace formula, measured from the first point to keep the numbers small.
        double twiceArea = 0.0;
        for (std::size_t i = 1; i + 1 < points.size(); i++) {
            const Vector u = points[i] - points[0];
            const Vector v = points[i + 1] - points[0];
            twiceArea += u.getX() * v.getY() - u.getY() * v.getX();
        }
        return 0.5 * twiceArea;
    }

    double TriangleArea(const Point& a, const Point& b, const Point& c) {
        return 0.5 * (b - a).crossProduct(c - a).magnitude();
    }

    bool Collinear(const Vector& a, const Vector& b) {
        return a.crossProduct(b).magnitude() <= CrossLimit(a.magnitude(), b.magnitude(), 0.0);
    }

    bool Collinear(const Point& a, const Point& b, const Point& c) {
        const Vector u = b - a;
        const Vector v = c - a;
        return u.crossProduct(v).magnitude() <= CrossLimit(u.magnitude(), v.magnitude(), CoordinateNoise({ a, b, c }));
    }

    bool Coplanar(const Vector& a, const Vector& b, const Vector& c) {
        const double limit = kAngularTolerance * a.magnitude() * b.magnitude() * c.magnitude();
        return std::fabs(a.dotProduct(b.crossProduct(c))) <= limit;
    }

    bool Coplanar(const Point& a, const Point& b, const Point& c, const Point& d) {
        const Vector u = b - a;
        const Vector v = c - a;
        const Vector w = d - a;
        const double lu = u.magnitude(), lv = v.magnitude(), lw = w.magnitude();
        const double limit = kAngularTolerance * lu * lv * lw
            + CoordinateNoise({ a, b, c, d }) * (lu * lv + lv * lw + lw * lu);
        return std::fabs(u.dotProduct(v.crossProduct(w))) <= limit;
    }
}
