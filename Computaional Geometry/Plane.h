#pragma once

#include "Vector.h"
#include "Point.h"

namespace Tensor {
    class Plane {
        friend ostream& operator<<(ostream& ostream,const Plane plane);
    private:
        Vector plane_Normal;
        double plane_Const;
        Point plane_Origin;
    public:
        Plane();
        //Plane(Vector& normal, float planeConst);
        Plane(Vector& normal, Point& planePoint);
        Plane(Point& pt1, Point& pt2, Point& pt3);
        ~Plane();

        Vector getPlaneNormal() const;
        double getPlaneConst() const;
        void print() const;
        Point getPlanePoint() const;
    };
}


