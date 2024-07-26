#pragma once
#include "Point.h"
#include "Line.h"
#include "Linesegment.h"
#include "Plane.h"
#include "Parallal.h"

namespace Tensor {
	class Intersection
	{
	public:
		Point static LineToPlane(Line line, Plane plane) {
			if (Parallal::LineToPlane(line, plane)) 
			{
				Point* nullPoint = nullptr;
				return *nullPoint;
			}

			double v1 = plane.getPlaneNormal().dotProduct(Vector(plane.getPlanePoint()));
			double v2 = plane.getPlaneNormal().dotProduct(Vector(line.GetPoint()));
			double v3 = plane.getPlaneNormal().dotProduct(line.GetDirection());


			double mover = (v1 - v2) / v3;
			return Point(line.GetPoint() + (line.GetDirection()*mover));
		}

		Line static PlaneToPlane(Plane plane1, Plane plane2) {
			if (Parallal::PlaneToPlane(plane1, plane2)) {
				Line* nullLine = nullptr;
				return *nullLine;
			}

			Vector firstNorm = plane1.getPlaneNormal();
			Vector secondNorm = plane2.getPlaneNormal();

			Vector lineDirection = firstNorm.crossProduct(secondNorm);

			double firstConst = plane1.getPlaneConst();
			double secondConst = plane2.getPlaneConst();


			double A[2][3] = { { firstNorm.getX(), firstNorm.getY(), firstNorm.getZ()},
					   { secondNorm.getX(), secondNorm.getY(), secondNorm.getZ()}};

			double b[2] = { firstConst, secondConst };

			// We can set z = 0 and solve for x and y
			double detA = A[0][0] * A[1][1] - A[0][1] * A[1][0];
			double detX = b[0] * A[1][1] - b[1] * A[0][1];
			double detY = A[0][0] * b[1] - A[1][0] * b[0];

			if (std::abs(detA) < 1e-6) {
				// The planes are parallel in the x-y plane, try solving with z = 0
				detA = A[0][1] * A[1][2] - A[0][2] * A[1][1];
				detX = b[0] * A[1][2] - b[1] * A[0][2];
				detY = A[0][1] * b[1] - A[1][1] * b[0];

				if (std::abs(detA) < 1e-6) {
					Line* nullLine = nullptr;
					return *nullLine;
				}
			}

			double x = detX / detA;
			double y = detY / detA;
			double z = 0;

			return Line(Point(x, y, z), lineDirection);
		}
	};
}

