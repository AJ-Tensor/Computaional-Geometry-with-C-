#ifndef _Projection_H_
#define _Projection_H_

#include "Point.h"
#include "Line.h"
#include "LineSegment.h"
#include "Vector.h"
#include <cmath>

namespace Tensor{

    class Projection
    {
        public:
        Point static PointToLine(const Point &pt, const Line &line)
        {
            Point lineOrigin= line.GetPoint();
            Vector lineDirection= line.GetDirection();
            Vector originToptVect= Vector{pt-lineOrigin};
            double dotProduct= originToptVect.dotProduct(lineDirection);
            double projectedVal= dotProduct/lineDirection.magnitude();
            Point projectedPt= lineOrigin+ lineDirection.GetNormal()*projectedVal;
            return projectedPt;
        }

        Point static PointToPlane(const Point &pt, const Plane &plane)
        {
             Point planePt= plane.getPlanePoint();
             Vector planePtToPtVector= Vector(pt-planePt);
             Vector tempPlaneNormal = plane.getPlaneNormal().GetNormal();
             double dotProduct = (planePtToPtVector.dotProduct(tempPlaneNormal))*(-1);
             tempPlaneNormal =  tempPlaneNormal*dotProduct;
             return pt+tempPlaneNormal;
        }

        LineSegment static LineSegmentToPlane(const LineSegment &lsg, const Plane &plane)
        {
            Point pt1= PointToPlane(lsg.GetStartPoint(),plane);
            Point pt2= PointToPlane(lsg.GetEndPoint(),plane);
            return LineSegment(pt1,pt2);
        }

        Line static LineToPlane(const Line &line, const Plane &plane)
        {
            Point pt1= PointToPlane(line.GetPoint(),plane);
            Point pt2= PointToPlane(line.GetPoint()+line.GetDirection(),plane);
            return Line(pt1,pt2);
        }
    };
}

#endif // _Projection_H_
