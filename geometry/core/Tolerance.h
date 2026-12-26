#pragma once

// Tolerances used by the whole library.
//
// Never compare a cross product or a dot product with a fixed number: those values grow with the
// size of the shape. Compare them with a limit that is scaled by the lengths involved
// (see operations/Orientation.cpp and operations/Parallel.cpp).
namespace Tensor {

    // Two directions count as parallel when the sine of the angle between them is below this.
    inline constexpr double kAngularTolerance = 1e-9;

    // Limits for comparing plain numbers (see AlmostEqual).
    inline constexpr double kAbsoluteTolerance = 1e-9;
    inline constexpr double kRelativeTolerance = 1e-9;

    // True when a and b differ only by rounding noise.
    bool AlmostEqual(double a, double b);
}
