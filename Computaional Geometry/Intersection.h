#pragma once
#include <cmath>
#include "Point.h"
#include "Line.h"
#include "Linesegment.h"
#include "Plane.h"
#include "Parallal.h"
#include "Conversion.h"

// Intersection.h
// --------------
// Intersections between geometric objects in 3D.
//
// FIX (compared to the first version of this file):
//   The old code returned "*nullPoint" / "*nullLine" when there was no intersection.
//   Dereferencing a null pointer is undefined behaviour (it crashes). 
//
// Usage example:
//     Plane p1(...), p2(...);
//     Line result(Point(0, 0, 0), Vector(1, 0, 0));   // Line has no default constructor, so give it any dummy value
//                                                     // (careful: `Line result(Point(), Vector());` would be parsed as a
//                                                     //  function declaration, not a variable!)
//     if (Intersection::PlaneToPlane(p1, p2, result)) {
//         result.print();                      // only valid when the function returned true
//     }
namespace Tensor {
	class Intersection
	{
	public:
		// Intersection of a line with a plane.
		//
		// Math: a point on the line is  X = L0 + t*d   (L0 = line point, d = line direction)
		//       a point on the plane is any X with  n . X = n . P0   (n = normal, P0 = plane point)
		// Substituting the line into the plane equation:  n.L0 + t*(n.d) = n.P0
		//       =>  t = (n.P0 - n.L0) / (n.d)
		// If n.d == 0 the line runs parallel to the plane, so there is no (single) intersection.
		//
		// Returns true and fills `result` when the line crosses the plane, false when parallel.
		bool static LineToPlane(const Line& line, const Plane& plane, Point& result) {
			if (Parallal::LineToPlane(line, plane))
			{
				return false;
			}

			Vector n = plane.getPlaneNormal();
			double v1 = n.dotProduct(Vector(plane.getPlanePoint()));   // n . P0
			double v2 = n.dotProduct(Vector(line.GetPoint()));         // n . L0
			double v3 = n.dotProduct(line.GetDirection());             // n . d  (never ~0 here)

			double t = (v1 - v2) / v3;
			result = Point(line.GetPoint() + (line.GetDirection() * t));
			return true;
		}

		// Intersection of two planes (a line), or nothing when the planes are parallel.
		//
		// Math:
		//   * The line's direction is perpendicular to both normals:  d = n1 x n2
		//   * We still need ONE point on the line. Any point that satisfies both plane equations
		//         n1 . X = c1     and     n2 . X = c2
		//     works. A closed formula that always works (for every orientation of the planes) is
		//         X = ( c1 * (n2 x d)  +  c2 * (d x n1) ) / |d|^2
		//     You can verify it: n1 . X = c1 and n2 . X = c2 (the cross products cancel the other terms).
		//
		// FIX: the old version solved a 2x2 system for (x, y) and fell back to (y, z), but forgot the
		//      case where both fail (for example the planes x = 1 and z = 2, whose line runs along Y).
		//      It also divided by the determinant BEFORE checking whether it was zero.
		bool static PlaneToPlane(const Plane& plane1, const Plane& plane2, Line& result) {
			Vector n1 = plane1.getPlaneNormal();
			Vector n2 = plane2.getPlaneNormal();

			Vector d = n1.crossProduct(n2);                 // direction of the intersection line
			double dd = d.dotProduct(d);                    // |d|^2
			if (dd < TOLERANCE * TOLERANCE) {               // n1 and n2 are parallel -> planes are parallel
				return false;
			}

			double c1 = plane1.getPlaneConst();
			double c2 = plane2.getPlaneConst();

			Vector a = n2.crossProduct(d) * c1;             // c1 * (n2 x d)
			Vector b = d.crossProduct(n1) * c2;             // c2 * (d x n1)
			Point pointOnLine((a.getX() + b.getX()) / dd,
				(a.getY() + b.getY()) / dd,
				(a.getZ() + b.getZ()) / dd);

			result = Line(pointOnLine, d);
			return true;
		}
	};
}