#pragma once
#include <corecrt_math_defines.h>
#define TOLERANCE 0.000001

namespace Tensor {

    enum Position {
        Right, Left, Beyond, Behind, Between, Origin, Destination
    };

    static bool isEqual(double x, double y) {
        return fabs(x - y) < TOLERANCE;
    }
    
    /*double RadiToDegree(double rad)
    {
        return rad * 180 / M_PI;
    }*/
}

