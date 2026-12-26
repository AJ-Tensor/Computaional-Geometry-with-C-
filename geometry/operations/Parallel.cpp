#include "geometry/operations/Parallel.h"

#include "geometry/core/Tolerance.h"
#include "geometry/operations/Orientation.h"

#include <cmath>

namespace Tensor::Parallel {

    bool VectorToVector(const Vector& a, const Vector& b) {
        return Collinear(a, b);
    }

    bool LineToLine(const Line& a, const Line& b) {
        return VectorToVector(a.GetDirection(), b.GetDirection());
    }

    bool LineSegmentToLineSegment(const LineSegment& a, const LineSegment& b) {
        return VectorToVector(a.GetDirection(), b.GetDirection());
    }

    bool PlaneToPlane(const Plane& a, const Plane& b) {
        return VectorToVector(a.getPlaneNormal(), b.getPlaneNormal());
    }

    bool VectorToPlane(const Vector& vec, const Plane& plane) {
        // vec . n = |vec| |n| cos(angle to the normal); zero means vec lies along the plane.
        const Vector& normal = plane.getPlaneNormal();
        return std::fabs(vec.dotProduct(normal)) <= kAngularTolerance * vec.magnitude() * normal.magnitude();
    }

    bool LineToPlane(const Line& line, const Plane& plane) {
        return VectorToPlane(line.GetDirection(), plane);
    }

    bool LineSegmentToPlane(const LineSegment& segment, const Plane& plane) {
        return VectorToPlane(segment.GetDirection(), plane);
    }
}
