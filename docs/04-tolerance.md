# 4. Tolerance

[Contents](README.md) · Previous: [Vector products](03-vector-products.md) · Next: [Lines and planes](05-lines-and-planes.md)

**Source:** `geometry/core/Tolerance.h`, `Tolerance.cpp`

## The problem

A `double` stores about 16 significant digits, in binary. Just as 1/3 has no exact decimal form, 0.1 has no exact binary form:

```cpp
0.1 + 0.2 == 0.3     // false: the left side is 0.30000000000000004
```

In geometry this shows up everywhere. The points (0, 0), (0.1, 0.3) and (0.3, 0.9) lie on one line, yet their cross product comes out as 1.4e-17 instead of 0. So the question is never "is it zero?" but "is it close enough to zero?"

## Comparing two numbers: `AlmostEqual`

```cpp
bool AlmostEqual(double a, double b) {
    const double largest = std::max(std::fabs(a), std::fabs(b));
    return std::fabs(a - b) <= std::max(kAbsoluteTolerance, kRelativeTolerance * largest);
}
```

![The limit AlmostEqual uses](images/04-almost-equal.png)

There are two limits, and the larger one wins:

- **Absolute (1e-9)** for small numbers. Near zero a relative limit would shrink to nothing.
- **Relative (1e-9 × size)** for large numbers. Rounding errors grow with the number, so the limit must grow too.

There are versions for `Point` and `Vector` as well. They compare X, Y and Z one by one.

## Testing a cross product: never use a fixed limit

This is the most important lesson in the chapter. It is tempting to write:

```cpp
if (std::fabs(cross) < 1e-6)   // wrong
    return collinear;
```

![The same angle at three sizes](images/04-scale-problem.png)

All three triangles have the same shape and the same 45° angle. Their cross products differ by a factor of a trillion, because a cross product contains both *lengths*. With a slightly smaller shape than the first one, the fixed limit above calls a perfect 45° corner "straight".

The fix is to scale the limit by the lengths:

```text
|a × b| = |a| * |b| * sin(angle)

|a × b| <= 1e-9 * |a| * |b|     means     sin(angle) <= 1e-9
```

Now the test is about the **angle** only, and it works at any size. The test `OrientationDoesNotDependOnSize` checks this from 1e-9 to 1e9.

## Shapes far from the origin

At x = 1,000,000 a `double` has fewer digits left for the part after the decimal point. Subtracting two such coordinates loses accuracy, even if the shape is small. `Orientation.cpp` allows for that:

```cpp
double CoordinateNoise(std::initializer_list<Point> points) {
    // ... find the largest coordinate ...
    return 4.0 * std::numeric_limits<double>::epsilon() * largest;
}

double CrossLimit(double lengthU, double lengthV, double noise) {
    return kAngularTolerance * lengthU * lengthV + noise * (lengthU + lengthV);
}
```

The first part is the angle test. The second is the extra error that uncertain coordinates can cause.

## The constants

| Constant | Value | Used for |
|---|---|---|
| `kAngularTolerance` | 1e-9 | the sine of an angle: parallel, collinear, coplanar |
| `kAbsoluteTolerance` | 1e-9 | `AlmostEqual`, small numbers |
| `kRelativeTolerance` | 1e-9 | `AlmostEqual`, large numbers |

## Traps

- **"Almost equal" is not transitive.** a ≈ b and b ≈ c do not guarantee a ≈ c. Do not use it to sort or as a map key.
- **Small models.** `AlmostEqual` treats any two numbers less than 1e-9 apart as equal. If your whole model is that small, choose a larger unit.

## Exercises

1. Is `AlmostEqual(1e6, 1e6 + 1e-4)` true?
2. Two vectors have length 0.0005 and are perpendicular. What is their cross product, and what would a fixed limit of 1e-6 say?

<details><summary>Answers</summary>

1. Yes. The relative limit is 1e-9 × 1e6 = 1e-3, and the difference is only 1e-4.
2. 2.5e-7. The fixed limit would call them parallel, although they are at 90°. The test `ParallelDoesNotDependOnLength` uses exactly these numbers.

</details>

[Contents](README.md) · Previous: [Vector products](03-vector-products.md) · Next: [Lines and planes](05-lines-and-planes.md)
