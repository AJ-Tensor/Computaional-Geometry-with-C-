#pragma once

#include "geometry/core/Line.h"
#include "geometry/core/LineSegment.h"
#include "geometry/core/Plane.h"
#include "geometry/core/Point.h"

#include <optional>

// Projection: the closest point (or its image) on the target.
namespace Tensor::Projection {

    Point PointToLine(const Point& pt, const Line& line);
    Point PointToPlane(const Point& pt, const Plane& plane);
    LineSegment LineSegmentToPlane(const LineSegment& segment, const Plane& plane);

    // Empty when the line is perpendicular to the plane: its image is then a single point.
    std::optional<Line> LineToPlane(const Line& line, const Plane& plane);
}
