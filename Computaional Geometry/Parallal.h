#pragma once

#include "Vector.h"
#include "Line.h"
#include "Plane.h"
#include "Conversion.h"
#include <cmath>
namespace Tensor {
	class Parallal
	{
	public:
		bool static VectorToVector(Vector vec1, Vector vec2) {
			Vector crossProduct = vec1.crossProduct(vec2);
			double veclength = crossProduct.magnitude();
			if (veclength < TOLERANCE) {
				return true;
			}
			return false;
		}
		bool static LineToLine(Line line1, Line line2) {
			return VectorToVector(line1.GetDirection(), line2.GetDirection());
		}
		bool static LineSegmentToLineSegment(LineSegment lsg1, LineSegment lsg2) {
			return VectorToVector(lsg1.GetDirection(), lsg2.GetDirection());
		}
		bool static PlaneToPlane(Plane plane1, Plane plane2) {
			return VectorToVector(plane1.getPlaneNormal(), plane2.getPlaneNormal());
		}
		bool static VectorToPlane(Vector vec, Plane plane) {
			std::cout << vec << endl;
			std::cout << plane << endl;
			double dotProduct = vec.dotProduct(plane.getPlaneNormal());
			std::cout << dotProduct << endl;
			if (std::abs(dotProduct) <= TOLERANCE) {
				return true;
			}
			return false;
		}
		bool static LineToPlane(Line line, Plane plane) {
			return VectorToPlane(line.GetDirection(), plane);
		}
		bool static LineSegmentToPlane(LineSegment lsg, Plane plane) {
			return VectorToPlane(lsg.GetDirection(), plane);
		}
	};
}

