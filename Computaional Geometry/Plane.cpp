#include "Plane.h"
#include "Point.h"
#include "Vector.h"
#include <iostream>

using namespace std;
namespace Tensor
{
    Plane::Plane() {}

    //Plane::Plane(Vector& normal, float planeConst):plane_Normal{normal},plane_Const{planeConst}{}

    Plane::Plane(Vector& normal, Point& planePoint)
    {
        plane_Normal = normal;
        plane_Origin = planePoint;
        plane_Const = Vector{ planePoint }.dotProduct(normal);
    }

    Plane::Plane(Point& pt1, Point& pt2, Point& pt3) {
        Vector vec1 = pt2 - pt1;
        Vector vec2 = pt3 - pt1;
        plane_Normal = vec1.crossProduct(vec2);
        plane_Const = plane_Normal.dotProduct(Vector{ pt1 });//dot product of plane normal and point on plane.
        plane_Origin = Point(pt1);
    }

    Plane::~Plane() {}

    Vector Plane::getPlaneNormal() const {
        return this->plane_Normal;
    }

    double Plane::getPlaneConst() const {
        return this->plane_Const;
    }

    Point Plane::getPlanePoint() const {
        return this->plane_Origin;
    }

    void Plane::print() const {
        cout << "Printing Plane " << endl;
        cout << "\tNormal: ( " << plane_Normal.getX() << ", " << plane_Normal.getY() << ", " << plane_Normal.getZ() << " )" << endl;
        cout << "\tPlane Const: " << plane_Const << endl;
    }

    ostream& operator<<(ostream& ostream, const Plane plane) {

        ostream << plane.getPlanePoint()<<endl;
        ostream << plane.getPlaneNormal()<<endl;
        return ostream;
    }
}
