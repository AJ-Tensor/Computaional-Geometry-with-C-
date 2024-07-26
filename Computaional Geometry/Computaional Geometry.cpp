// Computaional Geometry.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <algorithm>
#include "Vector.h"
#include "Point.h"
#include "Line.h"
#include "Plane.h"
#include "Geo_Calculations.h"
#include "LineSegment.h"
#include "Conversion.h"
#include "Distance.h"
#include "Projection.h"
#include "Parallal.h"
#include "Intersection.h"
#include <string>


using namespace std;
using namespace Tensor;

int main() {

    Point pPt1(30, 2, 16);
    Point pPt2(5, 1, 16);
    Point pPt3(0, 20, 16);

    Plane plane(pPt1,pPt2,pPt3);

    Point sPt1(30, -10, 5);
    Point sPt2(6, -10, 15);
    Point sPt3(30, -10, -3);

    Plane slane(sPt1, sPt2, sPt3);

    cout<<Intersection::PlaneToPlane(slane, plane)<<endl;

    return 0;
}


// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
