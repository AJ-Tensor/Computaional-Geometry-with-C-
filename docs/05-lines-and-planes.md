# 5. Lines, segments and planes

[Contents](README.md) · Previous: [Tolerance](04-tolerance.md) · Next: [Orientation](06-orientation.md)

**Source:** `geometry/core/Line`, `LineSegment`, `Plane` (`.h` and `.cpp`)

## Line and LineSegment

![Line and segment](images/05-line-and-segment.png)

An infinite line cannot be stored point by point. One point on it and a direction are enough:

```text
X(t) = origin + t * direction        t is any number
```

Each value of t gives one point: t = 0 is the origin, t = 1 is one full direction further, and negative values lie behind. This is called the **parametric form**. It also works in 3D, unlike `y = mx + b`, which cannot even describe a vertical line.

A **segment** is the piece between two points. It is the same formula with t from 0 to 1.

```cpp
Line a(Point(1, 1), Vector(2, 1));                 // point + direction
Line b = Line::FromPoints(Point(1, 1), Point(3, 2)); // through two points: the same line

LineSegment s(Point(1, 1), Point(4, 5));           // start + end
LineSegment t(Point(1, 1), Vector(3, 4));          // start + offset: the same segment
```

| | `Line` | `LineSegment` |
|---|---|---|
| Length | infinite | finite |
| Direction can be zero? | no, throws `std::invalid_argument` | yes, both ends may be the same point |
| Default constructor | no | yes, both ends at the origin |

Because a `Line` is always valid, no function that receives one has to check it again. This pattern, "make bad objects impossible to create", is used throughout the library.

## Plane

A plane is an endless flat surface. It is stored as a **normal** (a vector at 90° to it) and one point on it.

![Two ways to make a plane](images/05-plane.png)

A point X is on the plane exactly when the way from P0 to X is perpendicular to the normal:

```text
n · (X - P0) = 0       or, multiplied out:       n · X = n · P0
```

The right-hand side does not depend on X, so it is calculated once and stored as the plane's constant, `getPlaneConst()`.

### From three points

Two edges of the triangle lie in the plane, so their cross product is perpendicular to it:

```cpp
return (b - a).crossProduct(c - a);
```

Example with A = (1, 0, 0), B = (0, 1, 0) and C = (0, 0, 1):

```text
B - A = (-1, 1, 0)      C - A = (-1, 0, 1)
n = (B - A) × (C - A) = (1, 1, 1)
constant = n · A = 1
```

So the plane is x + y + z = 1, which all three points satisfy.

If the points are on one line, the plane could still rotate around that line. The constructor throws `std::invalid_argument`.

## Traps

- **The normal is not a unit vector.** It keeps the length you gave it. If a formula needs length 1, call `Normalized()`, as the projection code does.
- **One plane, many descriptions.** Normals (0, 0, 1) and (0, 0, −5) describe the same flat surface. Do not compare two planes by comparing their normals with `==`.
- **The order of the three points sets the side** the normal points to. Swap two points and it flips.

## Exercises

1. Which point does the line with origin (1, 1) and direction (2, 1) reach at t = 3?
2. Is (2, 3, 5) on the plane with normal (0, 0, 1) through (0, 0, 5)?
3. Why does a `LineSegment` accept two equal points while `Line::FromPoints` does not?

<details><summary>Answers</summary>

1. (1 + 3·2, 1 + 3·1) = (7, 4).
2. Yes: n · X = 5, the same as the constant.
3. A segment of length zero is still a clear object, a single point. A line needs a direction, and two equal points give none.

</details>

[Contents](README.md) · Previous: [Tolerance](04-tolerance.md) · Next: [Orientation](06-orientation.md)
