#pragma once

#include "geometry/core/Line.h"
#include "geometry/core/LineSegment.h"
#include "geometry/core/Plane.h"
#include "geometry/core/Vector.h"

// Parallel tests. Only directions matter, not lengths. A zero vector (or a segment whose ends are
// the same point) counts as parallel to everything.
namespace Tensor::Parallel {

    bool VectorToVector(const Vector& a, const Vector& b);
    bool LineToLine(const Line& a, const Line& b);
    bool LineSegmentToLineSegment(const LineSegment& a, const LineSegment& b);
    bool PlaneToPlane(const Plane& a, const Plane& b);
    bool VectorToPlane(const Vector& vec, const Plane& plane);
    bool LineToPlane(const Line& line, const Plane& plane);
    bool LineSegmentToPlane(const LineSegment& segment, const Plane& plane);
}
