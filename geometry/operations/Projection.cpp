#include "geometry/operations/Projection.h"

#include "geometry/operations/Parallel.h"

namespace Tensor::Projection {

    Point PointToLine(const Point& pt, const Line& line) {
        const Vector direction = line.GetDirection().Normalized();
        return line.GetPoint() + direction * (pt - line.GetPoint()).dotProduct(direction);
    }

    Point PointToPlane(const Point& pt, const Plane& plane) {
        const Vector normal = plane.getPlaneNormal().Normalized();
        return pt - normal * (pt - plane.getPlanePoint()).dotProduct(normal);
    }

    LineSegment LineSegmentToPlane(const LineSegment& segment, const Plane& plane) {
        return LineSegment(PointToPlane(segment.GetStartPoint(), plane), PointToPlane(segment.GetEndPoint(), plane));
    }

    std::optional<Line> LineToPlane(const Line& line, const Plane& plane) {
        if (Parallel::VectorToVector(line.GetDirection(), plane.getPlaneNormal())) {
            return std::nullopt;
        }
        const Vector normal = plane.getPlaneNormal().Normalized();
        const Vector direction = line.GetDirection().Normalized();
        return Line(PointToPlane(line.GetPoint(), plane), direction - normal * direction.dotProduct(normal));
    }
}
