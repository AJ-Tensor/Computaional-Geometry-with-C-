#include "geometry/core/Tolerance.h"

#include <algorithm>
#include <cmath>

namespace Tensor {

    bool AlmostEqual(double a, double b) {
        const double largest = std::max(std::fabs(a), std::fabs(b));
        return std::fabs(a - b) <= std::max(kAbsoluteTolerance, kRelativeTolerance * largest);
    }
}
